fn main() {
    // 👇 告诉 linker 你的 .so 在哪里
    println!("cargo:rustc-link-search=native=../vulkan-window/build/");

    // 👇 链接你的 C++ 动态库
    println!("cargo:rustc-link-lib=dylib=VulkanWindow");

    // 👇 关键：补齐依赖（你用到了 GLFW + Vulkan）
    println!("cargo:rustc-link-lib=dylib=glfw");
    println!("cargo:rustc-link-lib=dylib=vulkan");

    //.so路径
    println!("cargo:rustc-link-arg=-Wl,-rpath,$ORIGIN/../../../vulkan-window/build/");
    // 👇 运行时自动从当前目录找 .so（不用再 export）
    //println!("cargo:rustc-link-arg=-Wl,-rpath,$ORIGIN");

    println!("cargo:rustc-link-lib=dylib=stdc++");
}