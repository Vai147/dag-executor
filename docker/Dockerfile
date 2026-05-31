# Reproducible dev/build image. Ships gcc + clang so sanitizer matrix
# matches CI. Build: docker build -f docker/Dockerfile -t dag-dev .
FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
      build-essential \
      g++ \
      clang \
      clang-format \
      clang-tidy \
      cmake \
      ninja-build \
      git \
      ca-certificates \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /workspace

# Default: configure + build + test with the debug preset.
CMD ["bash", "-lc", "cmake --preset debug && cmake --build --preset debug && ctest --preset debug"]
