# get required dependencies on Fedora (and other rpm based distributions using dnf)
sudo dnf install -y \
    gcc-c++ \
    make \
    git \
    rpm-build \
    alsa-lib-devel \
    pipewire-jack-audio-connection-kit-devel \
    ladspa-devel \
    libcurl-devel \
    freetype-devel \
    fontconfig-devel \
    libX11-devel \
    libXcomposite-devel \
    libXcursor-devel \
    libXext-devel \
    libXinerama-devel \
    libXrandr-devel \
    libXrender-devel \
    webkit2gtk4.1-devel \
    mesa-libGL-devel \
    mesa-libGLU-devel
