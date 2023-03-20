#!/usr/bin/env python3

import xml.etree.ElementTree as ET
from xml.etree.ElementTree import ElementTree
from getpass import getpass
import os

print("Setting up Maven configuration for RDK-C development")

if not os.path.exists("m2"):
    os.mkdir("m2")

print("Configuring Artifactory. Go to https//partners.artifactory.comcast.com/ui/admin/artifactory/user_profile")

username = input("Artifactory Username: ")
password = getpass("Artifactory API key: ")

repoIds = ["realtek", "sercomm_xhv1", "ambarella_doorcam", "ambarella", "sercomm_ambarella_xw3", "sercomm_ambarella_xcam2", "sercomm_realtek_xw4", "sercomm_xhc3", "soc_name", "generic"]

settings = ET.Element("settings", \
                      attrib = {
                        "xmlns": "http://maven.apache.org/SETTINGS/1.0.0",
                        "xmlns:xsi": "http://www.w3.org/2001/XMLSchema-instance",
                        "xsi:schemaLocation": "http://maven.apache.org/SETTINGS/1.0.0 https://maven.apache.org/xsd/settings-1.0.0.xsd"
                      })

localRepo = ET.SubElement(settings, "localRepository")
localRepo.text="${user.home}/.m2/repository"

servers = ET.SubElement(settings, "servers")

for name in repoIds:
    server = ET.SubElement(servers, "server")
    sid = ET.SubElement(server, "id")
    uname = ET.SubElement(server, "username")
    pwd = ET.SubElement(server, "password")

    sid.text = name
    uname.text = username
    pwd.text = password

# ET.indent(settings)
tree = ElementTree(settings)
tree.write("m2/settings.xml", encoding="utf8")

print("Invoke run.sh to launch the development container")
