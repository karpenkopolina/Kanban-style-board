cmake_minimum_required(VERSION 4.1)
project(untitled C)

set(CMAKE_C_STANDARD 11)

add_executable(Assignment_3_Polina_Brandon
        main.c
        display_board.c
        default_board.c
        helpers.c
        save_board.c
        edit_board.c
        edit_list.c
        load_from_file.c)
