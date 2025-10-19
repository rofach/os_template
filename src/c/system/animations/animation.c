#include "../text_functions/text.h"
#include "../random/random.h"
#include "animation.h"

#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25

int explosion_speed_divisor = 2;
int background_color = 0x0;
int object_background_color = 0x0;

typedef struct {
    int x, y;           
    int dx, dy;         
    const char **texture;
    int color;          
    int active;        
    int width, height;  
} AnimationObject;

typedef struct {
    int x, y;           
    int frame;          
    int active;
} Explosion;

const char *object1_texture[3] = {
    "----",
    "|  |",
    "----"
};

const char *object2_texture[3] = {
    "IIII",
    " XX ",
    "IIII"
};

AnimationObject object1 = {10, 5, 1, 1, object1_texture, 0xE, 1, 4, 3};
AnimationObject object2 = {60, 15, -1, -1, object2_texture, 0xC, 1, 4, 3};
Explosion explosion = {0, 0, 0, 0};

const char explosion_frames[5][7][8] = {
    {
        "       ",
        "   *   ",
        "  * *  ",
        " *   * ",
        "  * *  ",
        "   *   ",
        "       "
    },
    {
        "  ***  ",
        " * * * ",
        "*** ***",
        " * * * ",
        "*** ***",
        " * * * ",
        "  ***  "
    },
    {
        " ***** ",
        "** * **",
        "*******",
        "** * **",
        "*******",
        "** * **",
        " ***** "
    },
    {
        "  ***  ",
        " * * * ",
        "*** ***",
        " * * * ",
        "*** ***",
        " * * * ",
        "  ***  "
    },
    {
        "       ",
        "   *   ",
        "  * *  ",
        " *   * ",
        "  * *  ",
        "   *   ",
        "       "
    }
};


int check_collision(AnimationObject *obj1, AnimationObject *obj2) {
    int x_overlap = (obj1->x < obj2->x + obj2->width) && (obj1->x + obj1->width > obj2->x);
    int y_overlap = (obj1->y < obj2->y + obj2->height) && (obj1->y + obj1->height > obj2->y);
    return x_overlap && y_overlap;
}

void update_object(AnimationObject *obj) {
    if (!obj->active) return;
    
    obj->x += obj->dx;
    obj->y += obj->dy;
    
    if (obj->x <= 0 || obj->x >= SCREEN_WIDTH - obj->width) {
        obj->dx = -obj->dx;
        obj->x += obj->dx;
    }
    
    if (obj->y <= 0 || obj->y >= SCREEN_HEIGHT - obj->height) {
        obj->dy = -obj->dy;
        obj->y += obj->dy;
    }
}

void draw_object(AnimationObject *obj) {
    if (!obj->active) return;
    
    for (int row = 0; row < obj->height; row++) {
        const char *texture_row = obj->texture[row];
        for (int col = 0; col < obj->width && texture_row[col] != '\0'; col++) {
            int x = obj->x + col;
            int y = obj->y + row;
            int pos = y * SCREEN_WIDTH + x;
            print_text_no_cursor(&texture_row[col], obj->color, object_background_color, pos);
        }
    }
}

void start_explosion(int x, int y) {
    explosion.x = x;
    explosion.y = y;
    explosion.frame = 0;
    explosion.active = 1;
}

void reset_objects() {
    object1.x = random_range(10, SCREEN_WIDTH/2 - 10);
    object1.y = random_range(5, SCREEN_HEIGHT - object1.height - 5);
    object1.dx = random_range(0, 1) ? 1 : -1;
    object1.dy = random_range(0, 1) ? 1 : -1;
    object1.active = 1;
    
    object2.x = random_range(SCREEN_WIDTH/2 + 10, SCREEN_WIDTH - object2.width - 10);
    object2.y = random_range(5, SCREEN_HEIGHT - object2.height - 5);
    object2.dx = random_range(0, 1) ? 1 : -1;
    object2.dy = random_range(0, 1) ? 1 : -1;
    object2.active = 1;
}

void update_explosion(int ticks) {
    if (!explosion.active) return;
    
    
    if(ticks % explosion_speed_divisor == 0){
        explosion.frame++;

        if (explosion.frame >= 5) {
            explosion.active = 0;
            explosion.frame = 0;
            reset_objects();
        }
    }
}

void draw_explosion() {
    if (!explosion.active) return;
    
    const char (*frame)[8] = explosion_frames[explosion.frame];
    int start_x = explosion.x - 3;
    int start_y = explosion.y - 3; 
    
    for (int row = 0; row < 7; row++) {
        for (int col = 0; col < 7; col++) {           
                int x = start_x + col;
                int y = start_y + row;
                int pos = y * SCREEN_WIDTH + x;
                print_text(&frame[row][col], 0xE, object_background_color, pos);
        }
    }
}

void screensaver_animate(int ticks) 
{
    clear_screensaver();

    if (object1.active && object2.active && check_collision(&object1, &object2)) {
        int explosion_x = (object1.x + object2.x) / 2;
        int explosion_y = (object1.y + object2.y) / 2;
        start_explosion(explosion_x, explosion_y);
        
        object1.active = 0;
        object2.active = 0;
    }

    update_object(&object1);
    update_object(&object2);
    
    update_explosion(ticks);

    draw_object(&object1);
    draw_object(&object2);
    
    draw_explosion();
}

void clear_screensaver() 
{
    for (int i = 0; i < SCREEN_SIZE; i += 2) 
    {
        FRAMEBUFFER[i] = ' ';
        FRAMEBUFFER[i + 1] = get_text_color_with_background(background_color, background_color); 
    }
}