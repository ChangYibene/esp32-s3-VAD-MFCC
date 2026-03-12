# main/CMakeLists.txt

idf_component_register(
    SRCS "main.c"
    INCLUDE_DIRS "."
    REQUIRES osal bsp service app # 这里是关键！告诉编译器 main 依赖这四个组件
)