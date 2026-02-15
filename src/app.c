#include "raylib.h"

#ifndef RAYGUI_IMPLEMENTATION
#define RAYGUI_IMPLEMENTATION
#endif

#include "raygui.h"

int main()
{
    InitWindow(400, 400, "raygui - controls test suite");
    SetTargetFPS(60);
    bool showMessageBox = false;
    bool shouldClose = false;
    float sliderVal = 100;
    char buffer[256];
    GuiSetStyle(0, TEXT_SIZE, 18);
    
    while (!WindowShouldClose() && !shouldClose)
    {
        if (IsKeyPressed(KEY_Q))
            shouldClose = true;
    
        BeginDrawing();
        ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));
        if (GuiButton((Rectangle){24, 24, 120, 30}, "#191#Show Message"))
            showMessageBox = true;

        
        sprintf(buffer, "%.2f", sliderVal);
        GuiSlider((Rectangle){200,0, 100, 20}, "Min", buffer , &sliderVal, 10, 200);
        GuiLabel((Rectangle){50,50,(unsigned int)sliderVal,100}, "Test test");
        
        if (showMessageBox)
        {
            int result = GuiMessageBox((Rectangle){85, 70, 250, 100},
                                       "#191#Message Box", "Hi! This is a message!",
                                       "Nice;Cool");
            if (result > 0)
                showMessageBox = false;
            if (result == 0)
                shouldClose = true;
        }
        EndDrawing();
    }
    CloseWindow();
    return 0;
}