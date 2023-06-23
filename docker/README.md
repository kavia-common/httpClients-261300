# RDK-C

## Getting started

First, make sure you have python3 and docker installed.

1. Run setup.py
2. Run ./run.sh <user_name>

Once the image is built, use below command to get a container running:
dockerw <image_name:tag> <user_name>
Eg: ./dockerw rdkclegacy-1.0.0:sdoss244 sdoss244

"projects" is the working directory in the image

1. Find your [project](https://gerrit.teamccp.com/#/admin/projects/?filter=rdk%252Fprojects)
2. Download your project with `rdk_setup`, like this:

```
rdk_setup xhv1 --url ssh://gerrit.teamccp.com:29418/rdk/projects/sercomm/sercomm_xhv1@master --scm-type gclient
```
This will download the 'xhv1' device to the 'xvh1' directory (the first argument is a directory name of your choosing).

3. Build: `cd <project> && rdk_build -v`
