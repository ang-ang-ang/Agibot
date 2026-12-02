# Dockerfile for GDK docs site using mkdocs
FROM python:3.9

WORKDIR /app

COPY docs/docker/requirements.txt .
COPY mkdocs.yml .
COPY docs ./docs

RUN pip install -r requirements.txt -i https://pypi.tuna.tsinghua.edu.cn/simple

RUN mkdocs build

EXPOSE 8849

CMD ["mkdocs", "serve", "-a", "0.0.0.0:8849"]