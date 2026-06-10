#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>
#define ROWS 40
#define COLS 100
#define MAX_OBJECTS 20
#define CIRCLE    1
#define RECTANGLE 2
#define LINE      3
#define TRIANGLE  4
typedef struct {
    int type;
    int x1, y1;
    int x2, y2;
    int active;
} Object;
char buffer[ROWS][COLS];
Object objects[MAX_OBJECTS];
int objectCount = 0;
void initBuffer();
void displayPicture();
void drawCircle(int cx, int cy, int r);
void drawRectangle(int x1, int y1, int x2, int y2);
void drawLine(int x1, int y1, int x2, int y2);
void drawTriangle(int x1, int y1, int x2, int y2, int x3, int y3);
void addObject();
void deleteObject();
void modifyObject();
void redrawAll();
void showMenu();
void initBuffer() {
    for(int i = 0; i < ROWS; i++)
        for(int j = 0; j < COLS; j++)
            buffer[i][j] = ' ';
}
void displayPicture() {
    printf("+");
    for(int j = 0; j < COLS; j++) printf("-");
    printf("+\n");
    for(int i = 0; i < ROWS; i++) {
        printf("|");
        for(int j = 0; j < COLS; j++)
            printf("%c", buffer[i][j]);
        printf("|\n");
    }
    printf("+");
    for(int j = 0; j < COLS; j++) printf("-");
    printf("+\n");
}
void drawCircle(int cx, int cy, int r) {
    for(int i = 0; i < ROWS; i++) {
        for(int j = 0; j < COLS; j++) {
            double dx = (j - cx) * 0.5;
            double dy = (i - cy);
            double dist = sqrt(dx*dx + dy*dy);
            if(fabs(dist - r) < 1.0)
                buffer[i][j] = '*';
        }
    }
}
void drawRectangle(int x1, int y1, int x2, int y2) {
    for(int j = x1; j <= x2; j++) {
        if(y1 >= 0 && y1 < ROWS && j >= 0 && j < COLS)
            buffer[y1][j] = '_';
        if(y2 >= 0 && y2 < ROWS && j >= 0 && j < COLS)
            buffer[y2][j] = '_';
    }
    for(int i = y1; i <= y2; i++) {
        if(i >= 0 && i < ROWS && x1 >= 0 && x1 < COLS)
            buffer[i][x1] = '*';
        if(i >= 0 && i < ROWS && x2 >= 0 && x2 < COLS)
            buffer[i][x2] = '*';
    }
}
void drawLine(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;
    while(1) {
        if(x1 >= 0 && x1 < COLS && y1 >= 0 && y1 < ROWS)
            buffer[y1][x1] = '*';
        if(x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if(e2 > -dy) { err -= dy; x1 += sx; }
        if(e2 <  dx) { err += dx; y1 += sy; }
    }
}
void drawTriangle(int x1, int y1, int x2, int y2, int x3, int y3) {
    drawLine(x1, y1, x2, y2);
    drawLine(x2, y2, x3, y3);
    drawLine(x3, y3, x1, y1);
}
void redrawAll() {
    initBuffer();
    for(int i = 0; i < objectCount; i++) {
        if(objects[i].active == 0) continue;
        switch(objects[i].type) {
            case CIRCLE:
                drawCircle(objects[i].x1, objects[i].y1, objects[i].x2);
                break;
            case RECTANGLE:
                drawRectangle(objects[i].x1, objects[i].y1,
                              objects[i].x2, objects[i].y2);
                break;
            case LINE:
                drawLine(objects[i].x1, objects[i].y1,
                         objects[i].x2, objects[i].y2);
                break;
            case TRIANGLE:
                drawTriangle(objects[i].x1, objects[i].y1,
                             objects[i].x2, objects[i].y2,
                             objects[i].x2, objects[i].y1);
                break;
        }
    }
}
void addObject() {
    if(objectCount >= MAX_OBJECTS) {
        printf("Maximum objects reached!\n");
        return;
    }
    int type;
    printf("\nWhat shape to add?\n");
    printf("1. Circle\n");
    printf("2. Rectangle\n");
    printf("3. Line\n");
    printf("4. Triangle\n");
    printf("Choice: ");
    scanf("%d", &type);
    Object obj;
    obj.type   = type;
    obj.active = 1;
    switch(type) {
        case CIRCLE:
            printf("Enter center x y and radius: ");
            scanf("%d %d %d", &obj.x1, &obj.y1, &obj.x2);
            break;
        case RECTANGLE:
            printf("Enter top-left x y and bottom-right x y: ");
            scanf("%d %d %d %d", &obj.x1, &obj.y1, &obj.x2, &obj.y2);
            break;
        case LINE:
            printf("Enter start x y and end x y: ");
            scanf("%d %d %d %d", &obj.x1, &obj.y1, &obj.x2, &obj.y2);
            break;
        case TRIANGLE:
            printf("Enter top x y and base width: ");
            scanf("%d %d %d %d", &obj.x1, &obj.y1, &obj.x2, &obj.y2);
            break;
        default:
            printf("Invalid choice!\n");
            return;
    }
    objects[objectCount++] = obj;
    redrawAll();
    printf("Object added! ID = %d\n", objectCount);
}
void deleteObject() {
    if(objectCount == 0) {
        printf("No objects to delete!\n");
        return;
    }
    printf("Enter object ID to delete (1 to %d): ", objectCount);
    int id;
    scanf("%d", &id);
    if(id < 1 || id > objectCount) {
        printf("Invalid ID!\n");
        return;
    }
    objects[id-1].active = 0;
    redrawAll();
    printf("Object %d deleted!\n", id);
}
void modifyObject() {
    if(objectCount == 0) {
        printf("No objects to modify!\n");
        return;
    }
    printf("Enter object ID to modify (1 to %d): ", objectCount);
    int id;
    scanf("%d", &id);
    if(id < 1 || id > objectCount || objects[id-1].active == 0) {
        printf("Invalid or deleted object!\n");
        return;
    }
    Object *obj = &objects[id-1];
    switch(obj->type) {
        case CIRCLE:
            printf("Enter new center x y and radius: ");
            scanf("%d %d %d", &obj->x1, &obj->y1, &obj->x2);
            break;
        case RECTANGLE:
            printf("Enter new top-left x y and bottom-right x y: ");
            scanf("%d %d %d %d", &obj->x1, &obj->y1, &obj->x2, &obj->y2);
            break;
        case LINE:
            printf("Enter new start x y and end x y: ");
            scanf("%d %d %d %d", &obj->x1, &obj->y1, &obj->x2, &obj->y2);
            break;
        case TRIANGLE:
            printf("Enter new top x y and base width: ");
            scanf("%d %d %d %d", &obj->x1, &obj->y1, &obj->x2, &obj->y2);
            break;
    }
    redrawAll();
    printf("Object %d modified!\n", id);
}
void listObjects() {
    char *types[] = {"", "Circle", "Rectangle", "Line", "Triangle"};
    printf("\n===== OBJECT LIST =====\n");
    int found = 0;
    for(int i = 0; i < objectCount; i++) {
        if(objects[i].active) {
            printf("ID %d: %s\n", i+1, types[objects[i].type]);
            found = 1;
        }
    }
    if(!found) printf("No active objects!\n");
}
void showMenu() {
    printf("\n===== 2D GRAPHICS EDITOR =====\n");
    printf("1. Add Object\n");
    printf("2. Delete Object\n");
    printf("3. Modify Object\n");
    printf("4. Display Picture\n");
    printf("5. List Objects\n");
    printf("6. Clear Canvas\n");
    printf("7. Exit\n");
    printf("Choice: ");
}
int main() {
    initBuffer();
    int choice;
    while(1) {
        showMenu();
        scanf("%d", &choice);
        switch(choice) {
            case 1: addObject();     break;
            case 2: deleteObject();  break;
            case 3: modifyObject();  break;
            case 4: displayPicture(); break;
            case 5: listObjects();   break;
            case 6:
                initBuffer();
                objectCount = 0;
                printf("Canvas cleared!\n");
                break;
            case 7:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}