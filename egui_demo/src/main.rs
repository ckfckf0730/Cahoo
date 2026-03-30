use eframe::egui;

extern "C" {
    fn Init() -> i32;
}

extern "C" {
    fn CleanBuffer(r: f32,g: f32 , b: f32) -> i32;
}


fn main() -> Result<(), eframe::Error> {


    let options = eframe::NativeOptions::default();

    unsafe {
                        Init();
    }

    eframe::run_native(
        "Egui Minimal Demo",
        options,
        Box::new(|_cc| Box::new(MyApp::default())),
    )

    
}

#[derive(Default)]
struct MyApp {
    counter: i32,
    str: String,
    color: f32,
}

struct TestData {
    num1: i32,
    num2: f32,
}

impl MyApp {
    pub fn new(_cc: &eframe::CreationContext<'_>) -> Self {
        Self {
            color: 0.3, 
            str: String::new(),
            counter: 0,
        }
    }
}

impl eframe::App for MyApp {
    fn update(&mut self, ctx: &egui::Context, _frame: &mut eframe::Frame) {

        egui::CentralPanel::default().show(ctx, |ui| {
            ui.heading("Hello egui 👋");

            if ui.button("Click me").clicked() {
                self.counter += 1;
                self.color += 0.05;
                    let data = Box::new(TestData {
                    num1: 10,
                    num2: 3.14,
                    });

                    self.str.push('1');

                    unsafe {
                        CleanBuffer(0.0, self.color, self.color);
    }
                    
                }

            ui.label(&self.str);//(format!("Counter: {}", self.counter));
        });

    }
}

