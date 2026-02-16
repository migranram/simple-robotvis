#include "raylib.h"
#include "raymath.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "raygui.h"
#include "rcamera.h"

size_t readPCDFile(const char* path, Vector3** points_p)
{
    FILE* fptr;
    char buffer[256];
    float x, y, z;
    size_t N = 0;

    if (points_p == NULL)
        return 0;

    fptr = fopen(path, "r");

    if (fptr == NULL)
    {
        printf("The file is not opened.");
        return false;
    }

    for (size_t i = 0; i < 9; i++)
        fgets(buffer, 256, fptr); // Skip header

    if (fgets(buffer, 256, fptr) == NULL)
        return 0;

    size_t N_header;
    sscanf(buffer, "POINTS %zu", &N_header);
    printf("Allocating for %zu points\n", N_header);

    fgets(buffer, 256, fptr);

    *points_p = (Vector3*)malloc(N_header * sizeof(Vector3));

    while (fgets(buffer, 256, fptr) != NULL)
    {
        sscanf(buffer, "%f %f %f", &x, &y, &z);
        (*points_p)[N].x = x;
        (*points_p)[N].y = z;
        (*points_p)[N].z = -y;
        N++;
        // printf("[%zu] New point read: %.2f %.2f %.2f \n", N, x, y, z);
    }

    fclose(fptr);

    if (N != N_header)
        printf("Warning! Number of points read (%zu) is not the same as the header (%zu)!\n", N, N_header);

    return N;
}

Color ColormapTurbo(float t)
{
    t = Clamp(t, 0.0f, 1.0f);

    float r = 34.61f + t * (1172.33f + t * (-10793.56f + t * (33300.12f + t * (-38394.49f + t * 14825.05f))));
    float g = 23.31f + t * (557.33f + t * (1225.33f + t * (-3574.96f + t * (1971.53f))));
    float b = 27.2f + t * (3211.1f + t * (-15327.97f + t * (27814.0f + t * (-22569.18f + t * 6838.66f))));

    r = Clamp(r, 0.0f, 255.0f);
    g = Clamp(g, 0.0f, 255.0f);
    b = Clamp(b, 0.0f, 255.0f);

    return (Color){(unsigned char)r, (unsigned char)g, (unsigned char)b, 255};
}

void renderPointCloud(const Vector3* points, const size_t nPoints, const Camera* camera, Model* model, const float pointSize)
{
    if (nPoints > 0 && points != NULL)
    {
        for (size_t i = 0; i < nPoints; i++)
        {
            /* Currently rendering a texture in 3D. Other possibilites that may perform well are:
                - Get screen coords of 3D position and draw there a marker (in 2D)
                - Use gpu points or something like that?
            */
            Vector3 toCamera = Vector3Subtract(camera->position, points[i]);
            toCamera         = Vector3Normalize(toCamera);

            Vector3 rotationAxis = Vector3CrossProduct((Vector3){0.0f, 1.0f, 0.0f}, toCamera);
            rotationAxis         = Vector3Normalize(rotationAxis);

            float dot   = Vector3DotProduct((Vector3){0.0f, 1.0f, 0.0f}, toCamera);
            dot         = Clamp(dot, -1.0f, 1.0f);
            float angle = acosf(dot) * RAD2DEG;

            DrawModelEx(*model, points[i], rotationAxis, angle, (Vector3){pointSize, pointSize, pointSize}, ColormapTurbo((points[i].y + 1.0) / 3.0));
        }
    }
}

#define CAMERA_MOUSE_MOVE_SENSITIVITY 0.003f

void CustomCameraUpdate(Camera* camera)
{
    Vector2 mousePositionDelta = GetMouseDelta();

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) || IsKeyDown(KEY_SPACE))
    {
        CameraPitch(camera, -mousePositionDelta.y * CAMERA_MOUSE_MOVE_SENSITIVITY, true, true, false);
        CameraYaw(camera, -mousePositionDelta.x * CAMERA_MOUSE_MOVE_SENSITIVITY, true);
    }

    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
    {
        camera->target.x += mousePositionDelta.x * CAMERA_MOUSE_MOVE_SENSITIVITY;
        camera->target.z += mousePositionDelta.y * CAMERA_MOUSE_MOVE_SENSITIVITY;
    }

    CameraMoveToTarget(camera, -GetMouseWheelMove());

    extern void CameraMoveToTarget(Camera * camera, float delta);
    if (IsKeyPressed(KEY_KP_SUBTRACT))
        CameraMoveToTarget(camera, 2.0f);
    if (IsKeyPressed(KEY_KP_ADD))
        CameraMoveToTarget(camera, -2.0f);
}

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------

    int screenWidth  = 800;
    int screenHeight = 600;

    float pointSize = 0.005;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(screenWidth, screenHeight, "Raylib Point Cloud visualizer");

    // DisableCursor(); // Lock mouse to window center

    // Define the camera to look into our 3d world (first person)
    Camera3D camera   = {0};
    camera.position   = (Vector3){-8.0f, 8.0f, -8.0f}; // Camera position at ground level
    camera.target     = (Vector3){0.0f, 0.0f, 0.0f};   // Camera looking at point
    camera.up         = (Vector3){0.0f, 1.0f, 0.0f};   // Camera up vector
    camera.fovy       = 45.0f;                         // Camera field-of-view Y
    camera.projection = CAMERA_PERSPECTIVE;            // Camera projection type

    RenderTexture screen3DViewer = LoadRenderTexture(2 * screenWidth / 3, screenHeight);

    Vector3* points = NULL;
    size_t nPoints  = 0;

    nPoints = readPCDFile("./example.pcd", &points);

    Mesh planeMesh   = GenMeshPlane(5.0f, 5.0f, 1, 1);
    Model planeModel = LoadModelFromMesh(planeMesh);

    Image img = GenImageColor(64, 64, BLANK);
    ImageDrawRectangle(&img, 0, 0, 64, 64, WHITE);
    Texture2D billtex = LoadTextureFromImage(img);
    UnloadImage(img);

    planeModel.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = billtex;

    char buffer[256];
    SetTargetFPS(60);

    GuiSetStyle(0, TEXT_SIZE, 18);
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose()) // Detect window close button or ESC key
    {
        screenWidth  = GetScreenWidth();
        screenHeight = GetScreenHeight();

        if (IsWindowResized())
        {
            UnloadRenderTexture(screen3DViewer);
            screen3DViewer = LoadRenderTexture(2 * screenWidth / 3, screenHeight);
        }

        // Update
        //----------------------------------------------------------------------------------
        if (GetMouseX() > (screenWidth - screen3DViewer.texture.width) &&
            GetMouseY() > (screenHeight - screen3DViewer.texture.height))
            CustomCameraUpdate(&camera);
        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        //*****************************************
        // Draw the 3D viewer
        //*****************************************
        BeginTextureMode(screen3DViewer);
        ClearBackground(GRAY);

        BeginMode3D(camera);

        DrawGrid(40, 3.0f);

        DrawSphere(camera.target, 0.15, (Color){125, 125, 125, 125});
        DrawCylinderEx((Vector3){0, 0, 0}, (Vector3){1, 0, 0}, 0.05, 0.01, 32, RED);
        DrawCylinderEx((Vector3){0, 0, 0}, (Vector3){0, 1, 0}, 0.05, 0.01, 32, BLUE);
        DrawCylinderEx((Vector3){0, 0, 0}, (Vector3){0, 0, 1}, 0.05, 0.01, 32, GREEN);

        renderPointCloud(points, nPoints, &camera, &planeModel, pointSize);

        EndMode3D();

        DrawText("ESC to close", 10, 50, 10, WHITE);
        sprintf(buffer, "FPS: %d (%f ms)", GetFPS(), GetFrameTime());
        DrawText(buffer, 10, 65, 10, WHITE);

        EndTextureMode();
        // For embedded mode convert from texture to image here
        // Image result = LoadImageFromTexture(screen3DViewer.texture);
        //*****************************************

        //*****************************************cd
        // Actual render
        //*****************************************
        BeginDrawing();
        ClearBackground(WHITE);

        DrawTextureRec(screen3DViewer.texture,
                       (Rectangle){0.,
                                   0.,
                                   screen3DViewer.texture.width,
                                   -screen3DViewer.texture.height},
                       (Vector2){
                         screenWidth - screen3DViewer.texture.width,
                         screenHeight - screen3DViewer.texture.height},
                       WHITE);

        // Draw the 2D UI *****
        sprintf(buffer, "[%f]", pointSize);
        GuiSlider((Rectangle){90, 10, 80, 20}, "Point Size", buffer, &pointSize, 0.001, 0.04);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();
    //--------------------------------------------------------------------------------------

    return 0;
}