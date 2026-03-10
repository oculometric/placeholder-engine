# this will only run on Ubuntu!
cp /etc/apt/sources.list temp.list
echo "deb http://cz.archive.ubuntu.com/ubuntu plucky main universe" | tee -a /etc/apt/sources.list
apt-get update
apt install libglfw3-dev=3.4-3
apt install vulkan-tools libvulkan-dev vulkan-validationlayers spirv-tools
apt install libxxf86vm-dev libxi-dev libglm-dev
mv temp.list /etc/apt/sources.list
apt-get update

curl -o shaderc.tgz "https://storage.googleapis.com/shaderc/artifacts/prod/graphics_shader_compiler/shaderc/linux/continuous_clang_release/517/20260306-140205/install.tgz"
tar -xvf shaderc.tgz
cp install/bin/glslc /usr/local/bin/glslc
rm -r install
rm shaderc.tgz