//File: Storage of data
//  -Organizes the 3D world of objects into chunks for optimized rendering. Backend classes.
//Authors: Michael Philipov
#ifndef STORAGE_OF_OBJECTS
#define STORAGE_OF_OBJECTS

#include "planeCalc.hpp"
#include <queue>
#include <set>

#define CHUNK_SIZE 10

struct chunk_pos {
    int x, y, z;
    chunk_pos operator+(const chunk_pos& cp) {
        chunk_pos ret;
        ret.x = x + cp.x;
        ret.y = y + cp.y;
        ret.z = z + cp.z;
        return ret;
    }
    chunk_pos operator-(const chunk_pos& cp) {
        chunk_pos ret;
        ret.x = x - cp.x;
        ret.y = y - cp.y;
        ret.z = z - cp.z;
        return ret;
    }
    void operator=(const chunk_pos& cp) {
        this->x = cp.x;
        this->y = cp.y;
        this->z = cp.z;
    }
    bool operator>(const chunk_pos& cp) const { // >, < not useful operators
        if (x != cp.x) {
            return x > cp.x;
        }
        if (y != cp.y) {
            return y > cp.y;
        }
        return z > cp.z;
    }
    bool operator<(const chunk_pos& cp) const {
        if (x != cp.x) {
            return x < cp.x;
        }
        if (y != cp.y) {
            return y < cp.y;
        }
        return z < cp.z;
    }
    bool operator==(const chunk_pos& cp) const {
        return x == cp.x && y == cp.y && z == cp.z;
    }
};
class chunk {
    public:
        std::vector<object> objects;
        std::vector<light> lights;
        chunk() {}
        void add(object o) {
            objects.push_back(o);
        }
        void Ladd(light l) {
            lights.push_back(l);
        }
};
class World {
    std::vector<std::vector<std::vector<chunk>>> map;
    int size; chunk_pos cent; int wid,dep,hei; //width, depth, height
            //Recusively adds light to every chunk affected by a light
    void addLight(light l,
            std::queue<chunk_pos> next, 
            std::set<chunk_pos> done,
            chunk_pos init_chunk,
            float light_cutoff) {
        int size = next.size();
        int dirX[6] = {1,0,0,-1,0,0};
        int dirY[6] = {0,1,0,0,-1,0};
        int dirZ[6] = {0,0,1,0,0,-1};
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < 6; j++) {
                chunk_pos temp;
                temp.x = next.front().x + dirX[j];
                temp.y = next.front().y + dirY[j];
                temp.z = next.front().z + dirZ[j];
                if (done.count(temp) == 0) { next.push(temp); done.insert(temp); };
            }
            next.pop();
        }
        if (l.brightness(dist(init_chunk.x*10.0, init_chunk.y*10.0, init_chunk.z*10.0
                    ,next.front().x*10.0, next.front().y*10.0, next.front().z*10.0)) > light_cutoff) {
            if (next.front().x < wid //Making sure its not out of bounds
                    && next.front().y < dep
                    && next.front().z < hei) {
                addLight(l,next,done,init_chunk,light_cutoff);
            }
        }
        int siz = next.size();
        for (int i = 0; i < siz; i++) {
            map[next.front().x][next.front().y][next.front().z].lights.push_back(l);
        }
    }
    public:
    World(int w = 10,int d = 10, int h = 10) {
        size = w * d * h; wid = w; dep = d; hei = h;
        cent.x = w/2; cent.y = d/2; cent.z = h/2;
        for (int i = 0; i < w; i++) {
                std::vector<std::vector<chunk>> tempVec1; //outer
                for (int j = 0; j < d; j++) {
                    std::vector<chunk> tempVec2; //inner
                    for (int k = 0; k < h; k++) {
                        tempVec2.emplace_back(chunk());
                    }
                    tempVec1.push_back(tempVec2);
                }
                map.push_back(tempVec1);
            }
        }
        chunk get(int a, int b,int c) {
            if (a > size-1 || a < 0 || b > size-1 || b < 0) {
                throw std::out_of_range("Index out of bounds");
            }
            return map[a][b][c];//map[a][b][c];
        }
        chunk chunkAt(float x, float y, float z) {
            int a = cent.x + static_cast<int>(x/10.0);
            int b = cent.y + static_cast<int>(y/10.0);
            int c = cent.z + static_cast<int>(z/10.0);
            return map[a][b][c];
        }
        chunk_pos chunk_posAt(float x, float y, float z) {
            chunk_pos ret;
            ret.x = cent.x + static_cast<int>(x/10.0);
            ret.y = cent.y + static_cast<int>(y/10.0);
            ret.z = cent.z + static_cast<int>(z/10.0);
            return ret;
        }
        void addObject(object o) {
            chunk_pos cp = chunk_posAt(o.position.x,o.position.y,o.position.z);
            map[cp.x][cp.y][cp.z].objects.push_back(o);
        }
        void addLight(light l) {
            chunk_pos init_chunk = chunk_posAt(l.position.x,l.position.y,l.position.z);
            std::queue<chunk_pos> next; next.push(init_chunk);
            std::set<chunk_pos> done; done.insert(init_chunk);
            addLight(l,next,done,init_chunk,0.1);
        }
        int centerX() {
            return cent.x;
        }
        int centerY() {
            return cent.y;
        }
        int centerZ() {
            return cent.z;
        }
        int width() { return wid; }
        int depth() { return dep; }
        int height() { return hei; }
        
};

#endif
