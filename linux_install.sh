# this will only run on Ubuntu!
apt install vulkan-tools
apt install libvulkan-dev
apt install vulkan-validationlayers spirv-tools
apt install libxxf86vm-dev
apt install libxi-dev
apt install libglfw3-dev
apt install libglm-dev

curl -o shaderc.tgz "https://storage.googleapis.com/shaderc/artifacts/prod/graphics_shader_compiler/shaderc/linux/continuous_clang_release/517/20260306-140205/install.tgz"
tar -xvf shaderc.tgz
cp install/bin/glslc /usr/local/bin/glslc
rm install
rm shaderc.tgz