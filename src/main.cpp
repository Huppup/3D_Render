//File: Main file
//  -Organizes and connects all the library and performs the drawing on the screen functions.
//  -Implements SDL window manager, incorporates world and chunk classes from storage together.
//Authors: Michael Philipov
#include "../lib/planeCalc.hpp"
#include "../lib/render.hpp"
#include "../lib/input.h"
#include "../lib/light.h"
#include "../lib/storage.h"
#include "../lib/quicksort.h"
#include <algorithm>
#include <functional>
#include <vector>
#include <string>
#include <cmath>
#include <ctime>


//Globals
#define FPS 60
#define FRAME_TIME (1000.0/FPS)
// SPEED in meters per second (divided by 1000 at use)
SDL_Renderer* renderer = nullptr;
SDL_Window* window = nullptr;
observer obs = observer(); int decel_factor = 20; //higher factor, slower deceleration
                            int render_distance = 80; //how many meters away you can see
int Mx = SCREEN_WIDTH/2; int My = SCREEN_HEIGHT/2; //Mouse x, mouse y
keyboardInput keyboard = keyboardInput();
World world = World(100,100,100);
//DEFINE THE PARAMETERS OF OBJECTS HERE. TESTING FILE!
rectangular_prism c = rectangular_prism(0,29,2
                ,4,10,100,255
                ,5,5,10
                ,0,0,0);
rectangular_prism rp2 = rectangular_prism(-40,30,0
                ,220,10,80,255
                ,12,12,0.5
                ,0,0,0);
rectangular_prism rp3 = rectangular_prism(50,15,13
                ,30,180,20,255
                ,15,3,2
                ,2.5,0.5,0.5);
spherical sp1 = spherical(0,10,0
                ,100,80,10,255
                ,12,6,6
                ,1.5,0.2,0
                ,0.8
        );
spherical sp2 = spherical(-30,-20,-10
                ,173,218,120,255,
                1,2,2,
                45,0.2,-3
                ,.24);
std::vector<object> tmp_obj = {c,rp2,rp3,sp1,sp2};
light l = light(0,50,0,
                1000);
light l2 = light(0,15,0,
                20); 
light l3 = light(-30,-20,-10,10);
light l4 = light(45,15,13,
                15);
std::vector<light> vl; 
int last_frame_time = 0;

bool drawTriangle(triangle tri, std::vector<light> vl) {
    //only works with triangles
    float b[3] = {0,0,0}; 
    for (int i = 0; i < vl.size(); i++) {
        for (int j = 0; j < 3; j++) {
            b[j] += vl[i].brightness(
                dist(tri.vertices[j].position.x,
                    tri.vertices[j].position.y,tri.vertices[j].position.z
                ,vl[i].position.x,vl[i].position.y,vl[i].position.z)); 
        }
    }
    for (int i = 0; i < 3; i++) {
        tri.vertices[i].r = tri.vertices[i].r * b[i];
        tri.vertices[i].g = tri.vertices[i].g * b[i];
        tri.vertices[i].b = tri.vertices[i].b * b[i];
    }
    spot temp; 
    SDL_Vertex vertex[3];
    bool will_we_render = true;
    for (int i = 0; i < 3; i++) {
        temp = obs.intersect(tri.vertices[i].position);
        if (temp.x > 99999) { //I sent points that don't intersect with the screen into the stratosphere, so that is why this checks if a point no longer intersects the screen.
            will_we_render = false;
            break;
        }
        vertex[i].position.x = temp.x;
        vertex[i].position.y = temp.y;
        vertex[i].color.r = std::min(255,tri.vertices[i].r);
        vertex[i].color.g = std::min(255,tri.vertices[i].g);
        vertex[i].color.b = std::min(255,tri.vertices[i].b);
        vertex[i].color.a = 255;
    }
    if (will_we_render) {
        return SDL_RenderGeometry(renderer, NULL, vertex, 3, NULL, 0);
    }
    return will_we_render;
}
bool drawTriangles(std::vector<triangle> tris, std::vector<light> vl) {
    bool ret = true;
    for (int i = 0; i < tris.size(); i++) {
        if (!drawTriangle(tris[i],vl)) {
            ret = false;
        }
    }
    return ret;
}
void renderChunk(std::queue<chunk_pos> next, 
        //Breadth first search that expands, then retracts to render.
                std::set<chunk_pos> done,
                chunk_pos init_chunk,
                float rend_dist) {
    int size = next.size();
    int dirX[6] = {1,0,0,-1,0,0}; //The directions of the next chunks.
    int dirY[6] = {0,1,0,0,-1,0};
    int dirZ[6] = {0,0,1,0,0,-1};
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < 6; j++) {
            chunk_pos temp;
            temp.x = next.front().x + dirX[j];
            temp.y = next.front().y + dirY[j];
            temp.z = next.front().z + dirZ[j];
            if (dist(init_chunk.x*10.0, init_chunk.y*10.0, init_chunk.z*10.0
                        ,temp.x*10.0, temp.y*10.0, temp.z*10.0) <= rend_dist) {
                if (temp.x < world.width() //Making sure its not out of bounds
                        && temp.y < world.depth()
                        && temp.z < world.height()
                        && temp.x > -1
                        && temp.y > -1
                        && temp.z > -1) {
                    if (done.count(temp) == 0) {
                        next.push(temp); done.insert(temp); 
                    }
                }
            }   
        }
        next.pop();
    }
    if (dist(init_chunk.x*10.0, init_chunk.y*10.0, init_chunk.z*10.0
        ,next.front().x*10.0, next.front().y*10.0, next.front().z*10.0) <= rend_dist) {
        if (next.front().x < world.width() //Making sure its not out of bounds
            && next.front().y < world.depth()
            && next.front().z < world.height()
            && next.front().x > -1
            && next.front().y > -1
            && next.front().z > -1) {
            renderChunk(next,done,init_chunk,rend_dist);
        }
    }
    size = next.size();
    for (int i = 0; i < size; i++) { //Adding all faces to a list, sorting, and rendering
        std::vector<triangle> a_facade; 
        chunk temp = world.get(next.front().x,next.front().y,next.front().z);
        for (int j = 0; j < temp.objects.size(); j++) {
            for (int k = 0; k < sizeof(temp.objects[i].a) / sizeof(triangle); k++) {
                triangle tem = temp.objects[i].a[k];
                for (int l = 0; l < 3; l++) {
                    tem.id += dist(tem.vertices[l].position.x,
                                tem.vertices[l].position.y,
                                tem.vertices[l].position.z
                            ,obs.position.x,obs.position.y,obs.position.z);
                }
                a_facade.push_back(tem);
            }
        }
        std::sort(a_facade.begin(),a_facade.end());
        drawTriangles(a_facade,temp.lights);
        chunk_pos redo = next.front(); next.pop(); next.push(redo);
    }
}
void renderWorld() {
    chunk_pos init_chunk;
    init_chunk.x = world.centerX() + static_cast<int>(obs.position.x/10.0);
    init_chunk.y = world.centerY() + static_cast<int>(obs.position.y/10.0);
    init_chunk.z = world.centerZ() + static_cast<int>(obs.position.z/10.0);
    
    std::queue<chunk_pos> next; next.push(init_chunk);
    std::set<chunk_pos> done; done.insert(init_chunk);
    renderChunk(next,done,init_chunk,render_distance);
}
bool initialize_window() {
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        fprintf(stderr,"error init sdl\n");      
        return 0;
    }
    window = SDL_CreateWindow(
            "3D_Renderer", 
            SDL_WINDOWPOS_CENTERED, //XPos
            SDL_WINDOWPOS_CENTERED, //YPos
            SCREEN_WIDTH, //Width
            SCREEN_HEIGHT,  //Height
            SDL_WINDOW_BORDERLESS);
    if (!window) {
        fprintf(stderr,"error init window\n");      
        return 0;
    }
    renderer = SDL_CreateRenderer(window, -1, 0);
    if (!renderer) {
        fprintf(stderr,"error init render\n");
        return 0;
    }

    return 1;
}
void setup() {
    SDL_WarpMouseInWindow(window,SCREEN_WIDTH/2,SCREEN_HEIGHT/2);
vl.push_back(l); vl.push_back(l2); vl.push_back(l3); vl.push_back(l4);
world.addLight(l); world.addLight(l2); world.addLight(l3);
}
bool input() {
    SDL_Event e;
    if (SDL_PollEvent(&e)) {
        switch (e.type) {
            case SDL_QUIT:
                return false;
                break;
        }
        keyboard.update();
    }
    return true;
}
bool update() {
    bool move = false;

    float delta_time = (SDL_GetTicks() - last_frame_time) / 1000.0f; 
    last_frame_time += delta_time * 1000.0f;

    //All of this is xyz motion
    bool mF=true;bool mS=true;bool mV=true; //moving in a direction
    if (keyboard.W()) { obs.speedF+=(5*delta_time);mF = false; }
    if (keyboard.S()) { obs.speedF-=(5*delta_time);mF = false; }
    if (keyboard.A()) { obs.speedS+=(5*delta_time);mS = false; }
    if (keyboard.D()) { obs.speedS-=(5*delta_time);mS = false; }
    if (keyboard.space()) { obs.speedV+=(5*delta_time);mV = false; }
    if (keyboard.lshift()) { obs.speedV-=(5*delta_time);mV = false; }
    obs.speedF = obs.speedF - mF * (obs.speedF/decel_factor);
    obs.speedS = obs.speedS - mS * (obs.speedS/decel_factor);
    obs.speedV = obs.speedV - mV * (obs.speedV/decel_factor);


    pos velocity; velocity.x = 0; velocity.y = 0; velocity.z = 0; //velocity vector
    if (std::abs(obs.speedF) > 0.1) {
        velocity.x -= std::sin(obs.anglez) * obs.speedF * delta_time;   
        velocity.y += std::cos(obs.anglez) * obs.speedF * delta_time;   
        move = true;
    }
    if (std::abs(obs.speedS) > 0.1) {
        velocity.x += std::cos(obs.anglez) * obs.speedS * delta_time;   
        velocity.y += std::sin(obs.anglez) * obs.speedS * delta_time;   
        move = true;
    }
    if (std::abs(obs.speedV) > 0.1) {
        velocity.z = obs.speedV * delta_time;   
        move = true;
    }
    obs.position = obs.position + velocity;
    SDL_GetMouseState(&Mx,&My);
    if (std::abs(Mx - SCREEN_WIDTH/2) > 1) { //Checking whether the mouse has moved, and then moving the screen with it (and then moving the mouse back to the center)
        move = true;
        float chanX = Mx - (SCREEN_WIDTH/2);
        obs.anglez += 0.005*chanX;
        Mx = SCREEN_WIDTH/2;
        SDL_WarpMouseInWindow(window,SCREEN_WIDTH/2,SCREEN_HEIGHT/2);
    }
    return move;
}
void render() {
    SDL_SetRenderDrawColor(renderer,0,0,0,255);
    SDL_RenderClear(renderer);
    std::vector<triangle> a_facade; //collection of all the triangles to be rendered

    float f = OBS_TO_RECT_CENTER;
    
    for (int k = 0; k < tmp_obj.size(); k++) {
        for (int i = 0; i < tmp_obj[k].size; i++) { //size of the array
        triangle tem = tmp_obj[k].a[i];
        tem.id = 0;
        for (int l = 0; l < 3; l++) {
            tem.id += dist(tem.vertices[l].position.x,
                        tem.vertices[l].position.y,
                        tem.vertices[l].position.z
                        // multiplying it by OBS_TO_RECT_CENTER works for some reason. This fixed 5 hours of debugging, so im gonna take this blessing and move on with my life.
                        
                        ,obs.position.x * f,obs.position.y * f,obs.position.z * f);
        }
        a_facade.push_back(tem);
        }
    }

    /*std::sort(a_facade.begin(), a_facade.end(),*/
    /*        [](triangle const &a, triangle const &b) {*/
    /*            return a.id >= b.id;*/
    /*        });*/
    //std::sort(a_facade.begin(),a_facade.end(), std::greater<triangle>());
    quickSort(a_facade,0,a_facade.size());
    std::reverse(a_facade.begin(), a_facade.end());
    // renderWorld();
    drawTriangles(a_facade,vl);
    SDL_RenderPresent(renderer);
    //printf("Obs Pos: %f %f %f\n", obs.position.x, obs.position.y, obs.position.z);
}
void destroy() { //quits all the running SDL programs
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}
int main() {
    bool running = initialize_window();

    setup();
    render();
    while (running) {
        running = input();
        if (update()) {
            render();
        }
    }
    destroy();
    return 0;
}
