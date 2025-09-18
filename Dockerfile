ARG ROS_DISTRO=humble

# Use ROS desktop full docker image
FROM osrf/ros:${ROS_DISTRO}-desktop-full

# Update system
RUN apt update

WORKDIR /driver_challenge

# Remove "--executor sequential" to build faster on machines with more than 16gbs of RAM
RUN /bin/bash -c "source /opt/ros/${ROS_DISTRO}/setup.bash"

# Resolve build dependencies
RUN rosdep install --from-paths . --ignore-src -y

# Other useful arguments for colcon build:
#     --packages-up-to builds the package you want, plus all its dependencies, but not the whole workspace (saves time)
#     --symlink-install saves you from having to rebuild every time you tweak python scripts
#     --event-handlers console_direct+ shows console output while building (can otherwise be found in the log directory)
#     --executor sequential processes the packages one by one instead of using parallelism
# Build ROS package
RUN colcon build

# Add source files to .bashrc for automatic sourcing
RUN echo "source /opt/ros/${ROS_DISTRO}/setup.bash" >> /root/.bashrc
ENTRYPOINT ["/bin/bash"]
