#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
WORK="${ROOT}/.lvgl-browser-work"
UPSTREAM="${WORK}/lv_web_emscripten"
EMSDK="${WORK}/emsdk"

sudo apt-get update
sudo apt-get install -y git cmake ninja-build python3 build-essential libsdl2-dev

mkdir -p "${WORK}"
if [ ! -d "${UPSTREAM}/.git" ]; then
  git clone --recursive --branch release/nxp-v8.3.10-gg https://github.com/NXP/lv_web_emscripten.git "${UPSTREAM}"
else
  git -C "${UPSTREAM}" submodule update --init --recursive
fi

if [ ! -d "${EMSDK}/.git" ]; then
  git clone https://github.com/emscripten-core/emsdk.git "${EMSDK}"
fi
"${EMSDK}/emsdk" install latest
"${EMSDK}/emsdk" activate latest
source "${EMSDK}/emsdk_env.sh"

# Use the upstream LVGL 8.3.10 + SDL monitor port, but replace its demo entry point
# with this repository's real dashboard UI implementation.
cp "${ROOT}/simulator/main.cpp" "${UPSTREAM}/dashboard_preview_main.cpp"
cp "${ROOT}/simulator/include/Arduino.h" "${UPSTREAM}/Arduino.h"
cp "${ROOT}/dashboard/src/UI/ui_manager.cpp" "${UPSTREAM}/ui_manager.cpp"
cp "${ROOT}/dashboard/src/UI/ui_manager.h" "${UPSTREAM}/UI_ui_manager.h"

cat > "${UPSTREAM}/dashboard_preview_main.cpp" <<'EOF'
#include <cstdlib>
#include <SDL2/SDL.h>
#include <emscripten.h>
#include "lvgl/lvgl.h"
#include "lv_drivers/display/monitor.h"
#include "lv_drivers/indev/mouse.h"
#include "UI_ui_manager.h"

static lv_disp_draw_buf_t draw_buf;
static lv_color_t *draw_pixels = nullptr;

static void browser_loop(void *) {
    lv_timer_handler();
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
#if USE_MOUSE
        mouse_handler(&event);
#endif
    }
}

int main() {
    lv_init();
    monitor_hor_res = 480;
    monitor_ver_res = 320;
    monitor_init();

    draw_pixels = static_cast<lv_color_t *>(
        std::malloc(sizeof(lv_color_t) * monitor_hor_res * monitor_ver_res)
    );
    if (!draw_pixels) return 1;

    lv_disp_draw_buf_init(&draw_buf, draw_pixels, nullptr,
                          monitor_hor_res * monitor_ver_res);
    static lv_disp_drv_t display_driver;
    lv_disp_drv_init(&display_driver);
    display_driver.hor_res = monitor_hor_res;
    display_driver.ver_res = monitor_ver_res;
    display_driver.draw_buf = &draw_buf;
    display_driver.flush_cb = monitor_flush;
    lv_disp_drv_register(&display_driver);

    mouse_init();
    static lv_indev_drv_t pointer_driver;
    lv_indev_drv_init(&pointer_driver);
    pointer_driver.type = LV_INDEV_TYPE_POINTER;
    pointer_driver.read_cb = mouse_read;
    lv_indev_drv_register(&pointer_driver);

    setup_ui();
    emscripten_set_main_loop_arg(browser_loop, nullptr, -1, true);
    return 0;
}
EOF

cat > "${UPSTREAM}/CMakeLists.txt" <<'EOF'
cmake_minimum_required(VERSION 3.12)
project(dashboard_lvgl_browser LANGUAGES C CXX)

set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O2 -s USE_SDL=2")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2 -s USE_SDL=2")

include_directories(
  ${PROJECT_SOURCE_DIR}
  ${PROJECT_SOURCE_DIR}/lvgl
  ${PROJECT_SOURCE_DIR}/lvgl/src
  ${PROJECT_SOURCE_DIR}/lv_drivers
)

add_subdirectory(lvgl)
add_subdirectory(lv_drivers)

add_executable(index dashboard_preview_main.cpp ui_manager.cpp)
target_link_libraries(index lvgl lv_drivers)
set(CMAKE_EXECUTABLE_SUFFIX ".html")
set_target_properties(index PROPERTIES
  LINK_FLAGS "--shell-file ${PROJECT_SOURCE_DIR}/lvgl_shell.html -s SINGLE_FILE=1 -s ALLOW_MEMORY_GROWTH=1"
)
EOF

# The Arduino compatibility header must be visible to ui_manager.h.
cp "${UPSTREAM}/Arduino.h" "${UPSTREAM}/Arduino.h"
sed -i 's/#include "UI\/ui_manager.h"/#include "UI_ui_manager.h"/' "${UPSTREAM}/ui_manager.cpp"

# LVGL 8.x monitor dimensions and mouse support.
if [ -f "${UPSTREAM}/lv_drv_conf.h" ]; then
  sed -i 's/#define USE_MONITOR  *0/#define USE_MONITOR 1/' "${UPSTREAM}/lv_drv_conf.h" || true
  sed -i 's/#define USE_MOUSE  *0/#define USE_MOUSE 1/' "${UPSTREAM}/lv_drv_conf.h" || true
fi

cmake -S "${UPSTREAM}" -B "${UPSTREAM}/build" -G Ninja \
  -DCMAKE_C_COMPILER=emcc -DCMAKE_CXX_COMPILER=em++ \
  -DCMAKE_EXECUTABLE_SUFFIX=.html
cmake --build "${UPSTREAM}/build" --parallel 2

mkdir -p "${ROOT}/simulator/output"
cp "${UPSTREAM}/build/index.html" "${ROOT}/simulator/output/index.html"

echo
echo "Built: simulator/output/index.html"
echo "Starting local preview server on port 8000..."
cd "${ROOT}/simulator/output"
python3 -m http.server 8000
