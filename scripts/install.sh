#!/bin/bash

GDK_HOME=~/.cache/agibot/
mkdir -p $GDK_HOME

if [ -d "$GDK_HOME/app" ]; then
    rm -rf "$GDK_HOME/app"
fi

curl -o $GDK_HOME/server_installer.tar.gz http://10.42.1.101:8849/server_installer.tar.gz
tar -zxf $GDK_HOME/server_installer.tar.gz -C $GDK_HOME
rm -f $GDK_HOME/server_installer.tar.gz

echo "install.sh done"