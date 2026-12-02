#!/bin/bash

repo_dir=$(cd $(dirname $0)/../.. && pwd)

if [ "$(docker ps -aq -f name=gdk_doc_server)" ]; then
  docker rm -f gdk_doc_server
fi

docker build -f $repo_dir/docs/docker/Dockerfile -t gdk_doc_server:latest $repo_dir
docker run -d --restart=always --name gdk_doc_server -p 8849:8849 gdk_doc_server:latest