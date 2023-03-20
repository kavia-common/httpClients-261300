FROM ubuntu:bionic
ARG SSH_USER

ENV DEBIAN_FRONTEND=noninteractive
RUN dpkg --add-architecture i386

RUN apt update && apt install -y build-essential gettext bison \
libfile-slurp-perl gawk libncurses-dev autoconf flex doxygen \
libtool automake libpcre3 libpcre3-dev  zlib1g-dev libbz2-dev \
libssl-dev git git-svn python python-pip python-pexpect \
libc6:i386 zlib1g:i386 subversion libsvn-dev \
cmake pkgconf libglib2.0-dev time libstdc++6:i386 \
docker.io wget python-dulwich python-svn \
rsync git-lfs automake automake1.11 lynx monodoc-base \
texinfo maven strace gdb software-properties-common \
guile-2.0-libs unzip curl vim autopoint lib32z1 \
libdbus-1-dev libavahi-client-dev ninja-build \
libgirepository1.0-dev libcairo2-dev libreadline-dev

RUN add-apt-repository ppa:deadsnakes/ppa
RUN apt install -y python3.10 python3.10-venv python3.10-dev

RUN update-alternatives --install /usr/bin/python3 python3 /usr/bin/python3.6 1
RUN update-alternatives --install /usr/bin/python3 python3 /usr/bin/python3.10 2
RUN update-alternatives --set python3 /usr/bin/python3.10

# This project is so unmaintained/ancient that even autogen 5.18.12
# is "too new"

WORKDIR /tmp
RUN wget http://archive.ubuntu.com/ubuntu/pool/main/a/autogen/libopts25-dev_5.18.7-3_amd64.deb
RUN wget http://archive.ubuntu.com/ubuntu/pool/main/a/autogen/libopts25_5.18.7-3_amd64.deb
RUN wget http://archive.ubuntu.com/ubuntu/pool/universe/a/autogen/autogen_5.18.7-3_amd64.deb
RUN dpkg -i /tmp/*.deb
RUN rm /tmp/*.deb

RUN git config --system url.https://.insteadof git://
RUN git config --system user.name "${SSH_USER}"
RUN git config --system url."https://github.com/".insteadof git://github.com/
RUN git config --system url.ssh://rdkgerrithub.stb.r53.xcal.tv:29418.insteadOf https://rdkgerrithub.stb.r53.xcal.tv
RUN git config --system url.ssh://rdkgerrithub.stb.r53.xcal.tv:29418.pushInsteadOf https://rdkgerrithub.stb.r53.xcal.tv

RUN ln -sf /bin/bash /bin/sh

ARG UID
ARG GID
RUN groupadd -g ${GID} ${SSH_USER}
RUN useradd -u ${UID} -g ${GID} -ms /bin/bash ${SSH_USER}

WORKDIR /home/${SSH_USER}/tools

COPY tools /home/${SSH_USER}/tools/

RUN chmod 0755 /home/${SSH_USER}/tools/build_framework
RUN chmod 0755 /home/${SSH_USER}/tools/depot_tools
RUN chown -R ${SSH_USER}: /home/${SSH_USER}/tools/

RUN mkdir -p /home/${SSH_USER}/project-chip/zap && \
wget 'https://github.com/project-chip/zap/releases/download/v2022.12.8/zap-linux.zip' && \
unzip -d /home/${SSH_USER}/project-chip/zap ./zap-linux.zip && \
rm ./zap-linux.zip

RUN chmod 0755 /home/${SSH_USER}/project-chip/zap
RUN chown -R ${SSH_USER}: /home/${SSH_USER}/project-chip/

USER ${SSH_USER}
ENV PATH=${PATH}:/home/${SSH_USER}/tools/build_framework:/home/${SSH_USER}/tools/depot_tools
ENV PATH=${PATH}:/home/${SSH_USER}/project-chip/zap
