#!/bin/bash

GDK_HOME=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
mkdir -p $GDK_HOME

curl -o $GDK_HOME/examples.tar.gz http://10.42.1.101:8849/examples.tar.gz
tar -zxf $GDK_HOME/examples.tar.gz -C $GDK_HOME
rm -f $GDK_HOME/examples.tar.gz

echo "install_example.sh done"