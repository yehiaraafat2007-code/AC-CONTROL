// 0 stop, 1 forward, 2 reverse, 3 auto
// *26# saves 26 C
#include "Config.h"

int main(void)
{
    // Set up once, then keep checking the panel.
    App_Init();
    while (1) {
        App_Run();
    }
}