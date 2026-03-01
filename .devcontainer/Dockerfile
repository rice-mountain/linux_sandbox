FROM ubuntu:20.04

ENV DEBIAN_FRONTEND=noninteractive

# Prevent services from starting during package installation
RUN echo '#!/bin/sh\nexit 101' > /usr/sbin/policy-rc.d && chmod +x /usr/sbin/policy-rc.d

# Install required packages
RUN apt-get update && apt-get install -y \
    binutils \
    build-essential \
    golang \
    strace \
    sysstat \
    python3-matplotlib \
    python3-pil \
    fonts-takao \
    fio \
    qemu-kvm \
    virt-manager \
    libvirt-clients \
    virtinst \
    jq \
    docker.io \
    containerd \
    libvirt-daemon-system \
    sudo \
    && apt-get clean \
    && rm -rf /var/lib/apt/lists/* \
    && rm -f /usr/sbin/policy-rc.d

# Create a non-root user
ARG USERNAME=vscode
ARG USER_UID=1000
ARG USER_GID=${USER_UID}

RUN groupadd --gid ${USER_GID} ${USERNAME} \
    && useradd --uid ${USER_UID} --gid ${USER_GID} -m ${USERNAME} \
    && echo "${USERNAME} ALL=(ALL) NOPASSWD:ALL" >> /etc/sudoers.d/${USERNAME} \
    && chmod 0440 /etc/sudoers.d/${USERNAME}

# Add user to groups (libvirt, libvirt-qemu, kvm)
RUN usermod -aG libvirt ${USERNAME} \
    && usermod -aG kvm ${USERNAME} \
    && (getent group libvirt-qemu > /dev/null && usermod -aG libvirt-qemu ${USERNAME} || true)

USER ${USERNAME}

WORKDIR /workspace
