cmake_minimum_required(VERSION 3.8)
project(first_project)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(bunker_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)

# Crea l'eseguibile
add_executable(odometer src/odometer.cpp)


# e nella sezione ament_target_dependencies del tuo nodo:
ament_target_dependencies(odometer
  rclcpp
  bunker_msgs
  nav_msgs
  std_msgs
)

# Installa l'eseguibile
install(TARGETS odometer
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
