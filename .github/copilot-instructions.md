# ROS2 Robotics Course Development Guide

## Project Architecture
This is a Docker-based ROS2 Humble development environment for robotics coursework. The architecture separates host development from containerized ROS2 runtime:
- **Host**: Code editing, Docker management
- **Container**: ROS2 execution, compilation, simulation
- **Volumes**: `colcon_ws/` (source code), `bags/` (data recordings)

Key components:
- Colcon workspace in `colcon_ws/` for building ROS2 packages
- Pre-built Docker image with ROS2 Humble + robotics stack (MoveIt, Gazebo, etc.)
- Example packages demonstrating pub/sub patterns and launch configurations

## Development Workflow
1. **Initial Setup**: Run `./setup.sh` to create robotics group and set permissions
2. **Container Start**: Execute `./start.sh` to launch Docker container with GUI support
3. **Build Process**: Inside container, `cd colcon_ws && colcon build`
4. **Multi-terminal**: Use `tmux` or `./connect.sh` from new host terminals to attach
5. **GUI Apps**: X11 forwarding enabled for Gazebo, RViz, etc.

## Code Structure Patterns
### ROS2 C++ Nodes
Follow the standard pattern from `colcon_ws/src/cpp_pubsub/`:
- Inherit from `rclcpp::Node`
- Use smart pointers for publishers/subscribers
- Timer callbacks with `std::bind` and placeholders
- Example: `MinimalPublisher` class with timer-based publishing

### Package Organization
- `package.xml`: Declare dependencies (rclcpp, std_msgs)
- `CMakeLists.txt`: Define executables with `ament_target_dependencies`
- `src/`: Source files
- `launch/`: Python launch files for multi-node execution

### Launch Configurations
Use Python launch files (see `launch/launch2.launch.py`):
- `GroupAction` with `PushRosNamespace` for node isolation
- Topic remappings: `[('topic', 'chatter')]`
- Multiple robot namespaces (robot1, robot2) for simulation

## ROS2-Specific Conventions
- **Node Naming**: Descriptive names like "minimal_publisher"
- **Topic Naming**: Standard ROS conventions (/turtle1/pose, /cmd_vel)
- **QoS Profiles**: Default reliable/durable for robotics applications
- **Message Types**: Use std_msgs for simple data, custom msgs for complex structures
- **Parameter Handling**: Via node constructors and parameter services

## Build and Debug Commands
- **Build**: `colcon build --packages-select <package_name>`
- **Source**: `source install/setup.bash` after building
- **Run Node**: `ros2 run <package> <executable>`
- **Launch**: `ros2 launch <package> <launch_file>.launch.py`
- **Topics**: `ros2 topic list`, `ros2 topic echo /topic_name`
- **Nodes**: `ros2 node list`, `ros2 node info /node_name`

## Data Flow Patterns
- **Sensor Data**: Topics like /turtle1/pose (turtlesim/msg/Pose)
- **Control Commands**: /cmd_vel for velocity commands
- **Bag Recording**: `ros2 bag record <topics>` for data capture
- **Bag Playback**: `ros2 bag play <bag_file>` for simulation replay

## Key Files Reference
- `docker/Dockerfile`: Base image with ROS2 + robotics packages
- `start.sh`: Container launch with volume mounts and X11 forwarding
- `colcon_ws/src/cpp_pubsub/`: Complete C++ pub/sub example
- `bags/rosbag2_*/`: Recorded simulation data for testing
- `launch/launch2.launch.py`: Multi-robot namespace example

## Common Pitfalls
- Always source setup.bash after building
- Use absolute paths when mounting volumes
- GUI apps require X11 permissions (handled by start.sh)
- Build failures often need clean rebuild: `colcon build --packages-select <pkg> --cmake-clean-cache`</content>
<parameter name="filePath">/home/giuliano-livi/Desktop/Master/robotics-ros2/.github/copilot-instructions.md