#! /usr/sh
wd=${PWD}

if [[ "$OSTYPE" == "darwin"* ]]; then
    script_path=$(dirname $(realpath $0))
else 
    script_path=$(dirname $(realpath $BASH_SOURCE))
fi
package_name=ros2_control_debug_test
ws_path=$(dirname $(dirname $(dirname ${script_path})))

cd ${ws_path}
colcon build --packages-select ${package_name} --cmake-args -DCMAKE_BUILD_TYPE=Debug --symlink-install

cd ${wd}
