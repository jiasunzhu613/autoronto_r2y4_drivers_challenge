# autoronto_r2y4_driver_challenge Submission

## Prerequisites
- docker, docker-compose v2

## Overview
This submission of the driver challenge uses the ROS2 Humble Docker image as a dev environment. The ROS2 Humble base image is used within a Dockerfile in order to configure scripts to configure the build environment as well as the entrypoint to the container. 

Docker-compose is used alongside the Dockerfile to expose the host network, mount appropriate external folders as volumes and configure interactivity within the docker container.

## Development
1. To run the ROS2 Humble Docker environment, do:
`docker compose up -d`

2. Exec into the docker dev environment: 
`docker exec -it autoronto_r2y4_drivers_challenge-driver-1 /bin/bash`

3. Source the ROS2 overlay:
`source install/local_setup.bash`

4. Build the ROS2 Nodes
`colcon build`

5. In one terminal window, run:
`ros2 run autoronto_r2y4_drivers_challenge driver`

6. In another terminal window, run:
`ros2 run autoronto_r2y4_drivers_challenge watchdog`

7. In another terminal window, run the following two commands in sequence to change the state of the lifecycle node for the gps_driver node

    - Change state to configure: `ros2 lifecycle set /gps_driver configure`
    - Change state to activate: `ros2 lifecycle set /gps_driver activate`
