#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "cJSON.h"
#include "raylib.h"

typedef struct {
    double x;
    double y;
    double z;
} Point;

void drawPoint(Point p, double size, Color color) {
    DrawRectangle((int)(p.x- (size/2.0)), (int)(p.y-(size/2.0)), (int)(size), (int) (size), color);
}

Point mathToScreen(Point p, double winWidth, double winHeight) {
    Point np;

    np.x = ((p.x+1.0)/2.0)*winWidth;
    np.y = ((1.0-p.y)/2.0)*winHeight;
    np.z = p.z;
    return np;
}

Point project3D(Point p, double fov, double viewerDistance) {
    Point proj;
    double z = p.z + viewerDistance;

    if (z == 0.0) {
        z = 0.0001;
    }

    double factor = fov/z;
    proj.x = p.x * factor;
    proj.y = p.y * factor;

    proj.z = p.z;
    return proj;
}

Point rotateX(Point p, double angle) {
    Point rotated;
    rotated.x = p.x;
    rotated.y = p.y * cos(angle) - p.z * sin(angle);
    rotated.z = p.y * sin(angle) + p.z * cos(angle);
    return rotated;
}

Point rotateY(Point p, double angle) {
    Point rotated;
    rotated.x = p.x * cos(angle) + p.z * sin(angle);
    rotated.y = p.y;
    rotated.z = -p.x * sin(angle) + p.z * cos(angle);
    return rotated;
}

Point rotateZ(Point p, double angle) {
    Point rotated;
    rotated.x = p.x * cos(angle) - p.y * sin(angle);
    rotated.y = p.x * sin(angle) + p.y * cos(angle);
    rotated.z = p.z;
    return rotated;
}

char *readFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) return NULL;

    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *buffer = malloc(length + 1);
    fread(buffer, 1, length, file);
    buffer[length] = '\0';
    fclose(file);

    return buffer;
}

int main(int argc, char *argv[]) {

    if (argc < 2) {
        printf("Il manque le fichier JSON\n");
        printf("Utilisation : ./3D_viz <fichier json>\n");
        return 1;
    }

    char *json_str = readFile(argv[1]);
    if (!json_str) {
        printf("Erreur : Impossible de lire le fichier %s\n", argv[1]);
        return 1;
    }

    cJSON *json = cJSON_Parse(json_str);
    if (!json) {
        printf("Erreur : Le fichier JSON est mal formaté");
        return 1;
    }

    cJSON *json_vertices = cJSON_GetObjectItem(json, "vertices");
    cJSON *json_edges = cJSON_GetObjectItem(json, "edges");

    int num_vertices = cJSON_GetArraySize(json_vertices);
    int num_edges = cJSON_GetArraySize(json_edges);

    Point *vertices = malloc(num_vertices * sizeof(Point));
    int (*edges)[2] = malloc(num_edges * sizeof(*edges));

    for (int i = 0; i < num_vertices; i++) {
        cJSON *v = cJSON_GetArrayItem(json_vertices, i);
        vertices[i].x = cJSON_GetObjectItem(v, "x")->valuedouble;
        vertices[i].y = cJSON_GetObjectItem(v, "y")->valuedouble;
        vertices[i].z = cJSON_GetObjectItem(v, "z")->valuedouble;
    }

    for (int i = 0; i < num_edges; i++) {
        cJSON *e = cJSON_GetArrayItem(json_edges, i);
        edges[i][0] = cJSON_GetObjectItem(e, "from")->valueint;
        edges[i][1] = cJSON_GetObjectItem(e, "to")->valueint;
    }

    cJSON_Delete(json);
    free(json_str);
    
    const double winWidth = 800;
    const double winHeight = 800;
    const Color mochaBase   = (Color){ 30, 30, 46, 255 };
    const Color mochaMauve  = (Color){ 203, 166, 247, 255 };
    const double fov = 2.0; // Zoom
    const double viewerDistance = 4.0;

    InitWindow(winWidth, winHeight, "3D Vizualiser");
    SetTargetFPS(60);

    Point *screen_points = malloc(num_vertices * sizeof(Point));
    
    while(!WindowShouldClose()) {
        double angle = GetTime();

        BeginDrawing();
            ClearBackground(mochaBase);

                for (int i = 0; i < num_vertices; i++) {
                    Point p = vertices[i];
                    p = rotateX(p, angle * 2.0);
                    p = rotateY(p, angle);
                    p.z += 3.0; 

                    screen_points[i] = mathToScreen(project3D(p, fov, viewerDistance), winWidth, winHeight);
                }

                for (int i = 0; i < num_edges; i++) {
                    int A = edges[i][0];
                    int B = edges[i][1];

                    Point pointA = screen_points[A];
                    Point pointB = screen_points[B];

                    Vector2 vecA = {(float)(pointA.x), (float)(pointA.y)};
                    Vector2 vecB = {(float)(pointB.x), (float)(pointB.y)};
                    DrawLineEx(vecA, vecB, 2.0f, mochaMauve);
                }

        EndDrawing();
    }

    CloseWindow();

    free(screen_points);
    free(vertices);
    free(edges);

    return 0;
}
