# this will only run on Ubuntu!
apt install libglfw3-dev=3.4-3_amd64
apt install vulkan-tools libvulkan-dev vulkan-validationlayers spirv-tools
apt install libxxf86vm-dev libxi-dev libglm-dev

curl -o shaderc.tgz "https://storage.googleapis.com/shaderc/artifacts/prod/graphics_shader_compiler/shaderc/linux/continuous_clang_release/517/20260306-140205/install.tgz"
tar -xvf shaderc.tgz
cp install/bin/glslc /usr/local/bin/glslc
rm -r install
rm shaderc.tgz