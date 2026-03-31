use eframe::egui;

extern "C" {
    fn Init() -> i32;
}

extern "C" {
    fn CleanBuffer(r: f32,g: f32 , b: f32) -> i32;
}


pub fn init_vulkan() -> i32{
    unsafe{
        return Init();
    }
}

pub fn clean_buffer(r: f32,g: f32 , b: f32) -> i32{
    unsafe{
        return CleanBuffer(r, g, b);
    }
}
