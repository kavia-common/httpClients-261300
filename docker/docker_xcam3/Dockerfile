# syntax=docker/dockerfile:1
FROM ubuntu:xenial
ARG SSH_USER
# Add i386 arch so all dependencies will be found
RUN dpkg --add-architecture i386

# Update sources for maven3 dependency
RUN echo "deb http://ppa.launchpad.net/natecarlson/maven3/ubuntu precise main" >> /etc/apt/sources.list && \
echo "deb-src http://ppa.launchpad.net/natecarlson/maven3/ubuntu precise main" >> /etc/apt/sources.list

RUN DEBIAN_FRONTEND=noninteractive apt-get update && \
apt-get install -y apt-file && \
apt-file update

RUN DEBIAN_FRONTEND=noninteractive apt-get update && \
apt-get install -y \
ssh \
build-essential \
gettext \
bison \
libfile-slurp-perl \
gawk \
libncurses-dev \
autoconf \
flex \
doxygen \
libtool \
automake \
libpcre3 \
libpcre3-dev \
zlib1g-dev \
libbz2-dev \
subversion \
libssl-dev \
rpm \
python-pexpect \
python-argparse \
python-svn  \
tofrodos \
cmake \
uuid-dev \
ruby \
transfig \
libglib2.0-dev \
xutils-dev \
lynx-cur \
gperf \
autopoint \
gcj-jdk  \
unzip \
fakeroot \
maven \
ant \
squashfs-tools \
python-dev \
python-dulwich \
git-review \
libexpat1:i386 \
git \
libglapi-mesa:i386 \
libc6-dev \
libstdc++6 \
lib32stdc++6 \
zlib1g:i386 \
default-jdk \
default-jre \
bc \
vim \
lsb-release \
texinfo \
libcairo2-dev \
libreadline-dev \
time

# Run this separately since we need to allow unauthenticated
RUN apt-get install -y --allow-unauthenticated maven3
RUN git config --system url.https://.insteadof git://
RUN git config --system user.name "${SSH_USER}"
RUN git config --system url."https://github.com/".insteadof git://github.com/
RUN git config --system url.ssh://rdkgerrithub.stb.r53.xcal.tv:29418.insteadOf https://rdkgerrithub.stb.r53.xcal.tv
RUN git config --system url.ssh://rdkgerrithub.stb.r53.xcal.tv:29418.pushInsteadOf https://rdkgerrithub.stb.r53.xcal.tv

RUN ln -sf /bin/bash /bin/sh

ARG UID
ARG GID
RUN groupadd -f -g ${GID} ${SSH_USER}
RUN useradd -u ${UID} -g ${GID} -ms /bin/bash ${SSH_USER}

WORKDIR /home/${SSH_USER}/tools

COPY tools /home/${SSH_USER}/tools/

RUN chmod 0755 /home/${SSH_USER}/tools/build_framework
RUN chmod 0755 /home/${SSH_USER}/tools/depot_tools
RUN chown -R ${SSH_USER}: /home/${SSH_USER}/tools/

USER ${SSH_USER}
ENV PATH=${PATH}:/home/${SSH_USER}/tools/build_framework:/home/${SSH_USER}/tools/depot_tools
