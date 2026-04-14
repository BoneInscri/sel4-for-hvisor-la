# seL4 for LS3A5000/6000 (hvisor non-root)

A seL4 kernel that can be used to boot in the non-root zone of hvisor on LS3A5000/6000.

## Build Instructions

### Step 1: Set up the Docker environment

Enter the `script_docker` directory and run the setup scripts in order:

```sh
cd script_docker
bash step1.sh
bash step2.sh
```

### Step 2: Enter the build container

From the project root, launch the LoongArch container:

```sh
la-container
```

### Step 3: Build the kernel

Inside the container, create the build directory and run the build:

```sh
mkdir build_3A5000
cd build_3A5000
../init-build.sh -DPLATFORM=3A5000 -DLoongarch64=1 -DSIMULATION=1 && ninja
```

### Step 4: Generate `.bin` and `.S` files

Return to the project root and run `build.sh`:

```sh
cd ..
bash build.sh
```

The output images (`.bin` and `.S`) will be placed in `build_3A5000/images/`.
