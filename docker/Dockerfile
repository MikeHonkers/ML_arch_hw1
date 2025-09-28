FROM ubuntu:24.04

RUN apt-get update
RUN apt-get install -y git cmake build-essential gdb clang-format vim htop wget unzip
RUN apt-get install -y libeigen3-dev libtbb-dev libbenchmark-dev

COPY highway-install.sh /highway-install.sh
RUN chmod +x /highway-install.sh
RUN /highway-install.sh