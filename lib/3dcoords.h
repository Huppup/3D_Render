//File: 3D Coordinates
//  -The storage of coordinates, different structures for different purposes.
//Authors: Michael Philipov
#ifndef COORDINATES_3D
#define COORDINATES_3D

struct spot {
    int x,y;//meant for drawing on the screen. Barebone storage  
};
struct pos {
    float x,y,z;
    pos operator-(const pos& p) {
        pos ret;
        ret.x = x - p.x;
        ret.y = y - p.y;
        ret.z = z - p.z;
        return ret;
    }
    pos operator+(const pos& p) {
        pos ret;
        ret.x = x + p.x;
        ret.y = y + p.y;
        ret.z = z + p.z;
        return ret;
    }
    void operator=(const pos& p) {
        x = p.x;
        y = p.y;
        z = p.z;
    }
};
//Point not in use. For storing the rendering of a single point (not a face).
struct point {
    float x,y,z;
    //Color
    int r,g,b,a;
    int size;
    point operator-(const point& p) {
        point ret;
        ret.x = x - p.x;
        ret.y = y - p.y;
        ret.z = z - p.z;
        ret.r = r - p.r;
        ret.g = g - p.g;
        ret.b = b - p.b;
        ret.a = a - p.a;
        ret.size = size - p.size;
        return ret;
    }
    point operator+(const point& p) {
        point ret;
        ret.x = x + p.x;
        ret.y = y + p.y;
        ret.z = z + p.z;
        ret.r = r + p.r;
        ret.g = g + p.g;
        ret.b = b + p.b;
        ret.a = a + p.a;
        ret.size = size + p.size;
        return ret;
    }
    void operator=(const point& p) {
        this->x = p.x;
        this->y = p.y;
        this->z = p.z;
        this->r = p.r;
        this->g = p.g;
        this->b = p.b;
        this->a = p.a;
        this->size = p.size;
    }
};
struct vertex {
    pos position;
    //Color
    int r,g,b,a;
    vertex operator-(const vertex& v) {
        vertex ret;
        ret.position.x = position.x - v.position.x;
        ret.position.y = position.y - v.position.y;
        ret.position.z = position.z - v.position.z;
        ret.r = r - v.r;
        ret.g = g - v.g;
        ret.b = b - v.b;
        ret.a = a - v.a;
        return ret;
    }
    vertex operator+(const vertex& v) {
        vertex ret;
        ret.position.x = position.x + v.position.x;
        ret.position.y = position.y + v.position.y;
        ret.position.z = position.z + v.position.z;
        ret.r = r + v.r;
        ret.g = g + v.g;
        ret.b = b + v.b;
        ret.a = a + v.a;
        return ret;
    }
    void operator=(const vertex& v) {
        this->position.x = v.position.x;
        this->position.y = v.position.y;
        this->position.z = v.position.z;
        this->r = v.r;
        this->g = v.g;
        this->b = v.b;
        this->a = v.a;
    }
};
class face {
    public:
        int num_vert; //number of vertices
        vertex *vertices; //array of vertices
        face() { num_vert = 3; vertices = new vertex[num_vert]; }
        face(int n) { 
            num_vert = n;
            vertices = new vertex[num_vert]; 
        }
        /*
        ~face() {
            delete vertices; 
        }
        */
        void operator=(const face& t) {
            for (int i = 0; i < num_vert; i++) {
                this->vertices[i] = t.vertices[i];
            }
        }
};
struct triangle {
    vertex vertices[3];
    float id;
    void operator=(const triangle& t) {
        for (int i = 0; i < 3; i++) {
            vertices[i] = t.vertices[i];
        }
        id = t.id;
    }
    bool operator>(const triangle& t) const {
        return id > t.id;
    }
    bool operator<(const triangle& t) const {
        return id < t.id;
    }
    bool operator<=(const triangle& t) const {
        return id <= t.id;
    }
    bool operator>=(const triangle& t) const {
        return id >= t.id;
    }
    bool operator==(const triangle& t) const {
        return std::abs(id - t.id) < 0.000000001; 
    }
};
#endif
