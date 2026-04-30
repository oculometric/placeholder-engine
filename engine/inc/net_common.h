#pragma once

#include <memory>
#include <thread>
#include <mutex>
#include <deque>
#include <optional>
#include <vector>
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>

#define ASIO_STANDALONE
#define _WIN32_WINNT 0x0601
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <asio/include/asio.hpp>
#undef ERROR
#undef near
#undef far
#undef LoadImage
