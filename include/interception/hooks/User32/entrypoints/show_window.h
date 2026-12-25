/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#ifndef AI_SHOW_WINDOW_H
#define AI_SHOW_WINDOW_H

#include <windows.h>

namespace Interception
{
    namespace Hooks
    {
        namespace User32
        {
            BOOL WINAPI show_window(HWND,
                                    int);
        }
    }
}

#endif /* AI_SHOW_WINDOW_H */
