typedef struct{
    float x, y;
} Point2d;

Point2d center_origin(Point2d point, Point2d window_dimensions){
    float w= window_dimensions.x;
    float h= window_dimensions.y;
    return (Point2d) {point.x+w/2, point.y+h/2};
}

typedef struct{
    Point3d apex;
    Point3d axis;
} Ray;

typedef struct {
    Ray ray;
    float half_angle;
    Point3d up;
} Camera;

bool is_seen(Point3d point, Camera camera) {
    Point3d rel = vector_sub(point, camera.ray.apex); // convenience helper (X - P)
    Point3d axis = normalize(camera.ray.axis);

    float dot = dot_product(rel, axis);           // (X - P) · u
    float rel_len = magnitude(rel);               // ||X - P||
    float cos_a = cosf(camera.half_angle);          // cos(α)

    return (dot >= 0.0f) && (dot >= rel_len * cos_a);
}

Point2d xy_proj(Point3d point, Camera camera) {
    // Step 1: Compute the point relative to the camera position
    Point3d rel = vector_sub(point, camera.ray.apex);

    // Step 2: Extract camera orientation info
    Point3d camera_axis = normalize(camera.ray.axis); // forward
    Point3d up = normalize(camera.up);                // up vector
    Point3d right = normalize(cross_product(up, camera_axis));
    Point3d up_corrected = normalize(cross_product(camera_axis, right));

    // Step 3: Express 'rel' in the camera coordinate frame
    float x_cam = dot_product(rel, right);
    float y_cam = dot_product(rel, up_corrected);
    float z_cam = dot_product(rel, camera_axis);

    // Step 4: Perspective projection
    float focal_length = 200.0f;
    if (fabs(z_cam) < 1e-6f) z_cam = 1e-6f; // avoid division by zero

    Point2d xy;
    xy.x = (focal_length * x_cam) / z_cam;
    xy.y = (focal_length * y_cam) / z_cam;

    return xy;
}


Point3d camera_forward(Camera camera){
    return normalize(camera.ray.axis);
}
Point3d camera_back(Camera camera){
    return normalize(scalar_product(-1, camera.ray.axis));
}
Point3d camera_left(Camera camera){
        return normalize(cross_product(camera.ray.axis, camera.up));
}
Point3d camera_right(Camera camera){
    return normalize(cross_product(camera.up, camera.ray.axis));
}
Point3d camera_up(Camera camera){
    return normalize(scalar_product(-1, camera.up));
}
Point3d camera_down(Camera camera){
    return normalize(camera.up);
}

Camera move_camera(Point3d move_vector, Camera camera){
    Ray new_ray={
        .apex= vector_sum(camera.ray.apex, move_vector),
        .axis= camera.ray.axis
    };
    return (Camera){
        .ray=new_ray, 
        .half_angle=camera.half_angle,
        .up= camera.up
    };
}
Camera rotate_camera(Point3d rot_axis, Camera camera){

    float rot_theta= 0.01f;
    Point3d new_axis= rotate(camera.ray.axis, rot_axis, rot_theta);
    Point3d new_up= rotate(camera.up, rot_axis, rot_theta);

    Ray new_ray={
        .apex= camera.ray.apex,
        .axis= new_axis
    };
    return (Camera){
        .ray=new_ray, 
        .half_angle=camera.half_angle,
        .up=new_up
    };
}
Camera change_camera_fov(float delta_half_angle, Camera camera){
    return (Camera){
        .ray=camera.ray, 
        .half_angle=camera.half_angle+delta_half_angle,
        .up=camera.up
    };
}
void display_camera(Camera camera){
    
    printf("pos {%f,%f,%f}\naxis {%f,%f,%f}",
        camera.ray.apex.x, camera.ray.apex.y, camera.ray.apex.z,
        camera.ray.axis.x, camera.ray.axis.y, camera.ray.axis.z
    );
}
