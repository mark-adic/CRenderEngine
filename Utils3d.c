#define VTX_CUBE 8
#define X_AXIS {1, 0, 0}
#define Y_AXIS {0, 1, 0}
#define Z_AXIS {0, 0, 1}

typedef struct{
    float x, y, z;
} Point3d;
Point3d get_origin_3d(){
    return (Point3d) {0.0f, 0.0f, 0.0f};
}
bool is_zero_vector(Point3d p){
    return p.x==0 && p.y==0 && p.z==0;
}

typedef struct{
    Point3d centre;
    Point3d rotation;
    float side_length;
    float angle;

} Cube;

Point3d scalar_product(float u, Point3d p){
    return (Point3d){u*p.x, u*p.y, u*p.z};
}

Point3d vector_sum(Point3d v1, Point3d v2){
    return (Point3d){v1.x+v2.x, v1.y+v2.y, v1.z+v2.z};
}
Point3d vector_sub(Point3d v1, Point3d v2){
    return (Point3d){v1.x-v2.x, v1.y-v2.y, v1.z-v2.z};
}
Point3d cross_product(Point3d v1, Point3d v2){
    return (Point3d){
        v1.y * v2.z - v1.z * v2.y,
        v1.z * v2.x - v1.x * v2.z,
        v1.x * v2.y - v1.y * v2.x
    };
}
float dot_product(Point3d v1, Point3d v2){
    return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}

float magnitude(Point3d v){
    return sqrt(v.x*v.x + v.y*v.y + v.z*v.z);
}
float dist(Point3d v, Point3d u){
    return magnitude(vector_sub(v, u));
}

Point3d normalize(Point3d p){
    float mag = magnitude(p);
    return (Point3d){ p.x / mag, p.y / mag, p.z / mag };
}

float angle(Point3d v1, Point3d v2){
    return acosf(dot_product(v1, v2))/ (magnitude(v1)*magnitude(v2));
}

Point3d projection(Point3d a, Point3d b){
    return scalar_product(dot_product(a,b)/dot_product(b,b), b);
}

Point3d rotate(Point3d p, Point3d vec, float theta){
    
    if(is_zero_vector(vec)){
        return p;
    }
    vec= normalize(vec);
    
    Point3d term1 = scalar_product(cos(theta), p);
    Point3d term2 = scalar_product(sin(theta), cross_product(vec, p));
    Point3d term3 = scalar_product((1 - cos(theta)) * dot_product(p, vec), vec);
    return vector_sum(vector_sum(term1, term2), term3);
}

Point3d *get_cube_vertices(Cube cube){
    //float half_cube_diag= sqrt(3) * cube.side_length * 1.0/2.0;
    Point3d centre= cube.centre;
    Point3d rotation = cube.rotation;
    float angle= cube.angle;
    Point3d* vertices= malloc(sizeof(Point3d)*8);
    Point3d unit_vecs[8];
    for(int i=-1; i<= 1; i=i+2){
        for(int j=-1; j<= 1; j=j+2){
            for(int k=-1; k<= 1; k=k+2){
                int index = ((i+1)/2)*4 + ((j+1)/2)*2 + ((k+1)/2);
                unit_vecs[index]= (Point3d) {i, j, k};
            }
        }
    }
    
    for(int i=0; i< 8; i++){
        unit_vecs[i]= rotate(unit_vecs[i], rotation, angle);
    }
    for(int i=0; i< 8; i++){
        vertices[i]= scalar_product(cube.side_length/2, unit_vecs[i]); 
        vertices[i]= vector_sum(vertices[i], centre);
    }
    return vertices;
}
