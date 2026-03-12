# Rocket Control (OpenGL + GLUT)

This repo contains the rocket movement program in `rocket.cpp`.

## 1) Install dependencies

### macOS
GLUT/OpenGL frameworks are available by default with Xcode command line tools.

### Ubuntu/Debian
```bash
sudo apt update
sudo apt install -y freeglut3-dev
```

## 2) Build
```bash
make
```

## 3) Run and see output
```bash
make run
```
This opens a GUI window titled **"Rocket Control - W S A D"**.

### Controls
- `W` = move up
- `S` = move down
- `A` = move left
- `D` = move right
- `ESC` = quit

## If you don't see a window

### Linux server / container
You need a graphical display. If `DISPLAY` is not set, the app will exit with a message.

Options:
- Run on your desktop machine directly.
- Use SSH X11 forwarding:
  ```bash
  ssh -X user@host
  cd /path/to/shape-shifting
  make
  make run
  ```

### WSL on Windows
- Install an X server (e.g., VcXsrv) **or** use WSLg on Windows 11.
- Ensure `echo $DISPLAY` prints a value.
- Then run `make run` from WSL.
