# UniBots Nottingham Team A (2026 reference)

This archive is for the incoming Nottingham UniBots team. Use it to see how the 2026 robot was built, review the team's design decisions and find starting points for the new season.

## Start here

- [Robot front, camera and wiring](docs/photos/robot-front-camera-and-wiring.jpeg)
- [Robot side, wheels and control panel](docs/photos/robot-side-wheels-and-control-panel.jpeg)
- [2026 competition requirements and team notes](docs/competition-requirements.txt)

## Repository folders

| Folder | What you will find |
| --- | --- |
| [cad/](cad/) | Mechanical designs exported as STEP files. Browse [chassis versions](cad/chassis/), [camera and servo mounts](cad/mounts/) and [ball collection parts](cad/collection/), including ramps and scroller parts. Other exports sit directly in this folder. |
| [docs/](docs/) | The 2026 competition requirements, [robot photos](docs/photos/) and the original [demo placeholder](docs/demos/demo-evidence-placeholder.txt). |
| [firmware/](firmware/) | The archived [ESP32 firmware](firmware/main.cpp). It shows how the team drove the motors, read the IMU and received commands from the Raspberry Pi over serial. The archive has no ESP32 build configuration. |
| [scripts/](scripts/) | A small [checkout smoke-test script](scripts/check_pi_checkout.py) the team used to verify that a Git pull reached the Raspberry Pi. |
| [vision/](vision/) | An early [colour-based ball detection prototype](vision/balls.py), the YOLO [training notebook](vision/training/ping-pong-ball-model-training.ipynb) and [archived model weights](vision/models/weights.pt). The camera, AprilTag and main Python files are empty placeholders. |

Two chassis exports were originally labelled “current”. Both filenames preserve that label. The archive does not identify which one matches the photographed robot.

## YOLO training data

The [Roboflow Ping-Pong dataset (version 18)](https://universe.roboflow.com/sheng-f61ia/ping-pong-esmsx/dataset/18) contains images with object-detection labels. The training notebook downloads the dataset in YOLOv8 format and uses its images and labels to train a detector that draws bounding boxes around ping-pong balls. The notebook records the training process, while the separate `weights.pt` file is an archived model checkpoint.

## Git and GitHub resources

### Articles

- GitHub Docs walks you through your first branch, commit and pull request in the browser. [Hello World quickstart](https://docs.github.com/en/get-started/using-github/hello-world)
- Atlassian explains the command-line basics, including cloning, committing and syncing with a remote. [Git Tutorials and Training](https://www.atlassian.com/git/tutorials)

### YouTube videos

- Fireship gives a quick overview of staging, commits, branches and merges. [Git Explained in 100 Seconds](https://www.youtube.com/watch?v=hwP7WQkmECE)
- freeCodeCamp walks through setup, cloning, pushing and working with branches. [Git and GitHub for Beginners (68 minutes)](https://www.youtube.com/watch?v=RGOj5yH7evk)
