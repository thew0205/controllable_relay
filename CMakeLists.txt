# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(controllable_relay)
set(SRC src/main.c)
target_sources(app PRIVATE ${SRC})
target_compile_options(app PRIVATE -Werror -Wall -Wextra -Wshadow -Wdouble-promotion -Wformat)
