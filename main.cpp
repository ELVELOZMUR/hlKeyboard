#define HL_NAME(n) hlKeyboard_##n
#include <hl.h>

#ifdef _WIN32
#include <WinUser.h>
#include <Windows.h>
#include <spellcheck.h>
#endif

//TODO: Somehow get my hands on a Mac or something to be able to
//target MacOS. 

#include <iostream>

/*
    Returns a value between 0 to 3, each has 250ms.
    0 = 250ms,
    1 = 500ms,
    2 = 750ms,
    3 = 1000ms
*/
HL_PRIM int HL_NAME(getKeyboardDelay)() 
{
    #if defined(_WIN32)
    UINT delay = 0;
    SystemParametersInfo(0, SPI_GETKEYBOARDDELAY, &delay, 0);
    return (int) delay >> 4;
    #else
    return 3;
    #endif
}

/*
    Returns a value between 0 to 31,
    0 is 2.5 repeats per second,
    31 is 30 repeats per second.
*/
HL_PRIM int HL_NAME(getKeyboardRepeatSpeed)()
{
    #if defined(_WIN32)
    DWORD speed = 0;
    SystemParametersInfo(0, SPI_GETKEYBOARDSPEED, &speed, 0);
    return (int) speed >> 4;
    #else
    return 31;
    #endif
}

/*
    Translates a scan code to a UTF-16 character.
    You must pass a 256 byte buffer to avoid reallocation to the function.
*/
HL_PRIM vbyte* HL_NAME(scancodeToLetter)(int code, vbyte *keyBuffer)
{
    #if defined(_WIN32)
    HKL layout = GetKeyboardLayout(0);
    UINT character = MapVirtualKeyEx(code, MAPVK_VSC_TO_VK_EX, layout);

    WCHAR buffer[4] = {0};
    GetKeyboardState(keyBuffer);
    
    int result = ToUnicodeEx(character, code, keyBuffer, buffer, 3, 0, layout);

    return hl_copy_bytes((vbyte*) buffer, (wcslen(buffer) + 1) * sizeof(WCHAR));
    #endif
}

/*
    Gets the keyboard layout name
*/
HL_PRIM vbyte* HL_NAME(getLayout)()
{
    #if defined(_WIN32)
    char buffer[KL_NAMELENGTH];
    GetKeyboardLayoutNameA(buffer);
    return hl_copy_bytes((vbyte*) buffer, KL_NAMELENGTH);
    #endif
}

/*
    This function attempts to secure input in the application to 
    have better security in password fields.
    On MacOS: This function
    on Windows: Since windows doesn't have any way to secure input to stop keyloggers (to my knowledge), the best is RawInput 
    to stop at least hooks
    On Linux: Wayland provides safety built-in, X11 is risky because we can provoke a system-wide input prevention. Deemed unsafe to use. 
*/
HL_PRIM int HL_NAME(secureInput)() {
    #ifdef __APPLE__
        #ifdef TARGET_OS_OSX
            //place secure input code here
        #endif
    #elif defined(_WIN32)
        //uhhh, pass a callback and we read manually into it?
    #endif
}

DEFINE_PRIM(_I32, getKeyboardDelay, _VOID);
DEFINE_PRIM(_I32, getKeyboardRepeatSpeed, _VOID);
DEFINE_PRIM(_BYTES, scancodeToLetter, _I32);
DEFINE_PRIM(_BYTES, getLayout, _VOID);
DEFINE_PRIM(_I32, secureInput, _VOID);