FROM ubuntu:26.04@sha256:c098726dd9b9733f3e885f8de0ef375206a311b0a317eadc40d347b1115fb944

RUN apt update && apt install socat adduser -y

WORKDIR /app
COPY ./app/main ./main
COPY ./app/flag.txt /flag.txt

# run as non-root
RUN adduser user
RUN chown user:user main
RUN chown 500 main
RUN chown 400 /flag.txt
USER user

CMD ["socat", "tcp-l:9103,fork,reuseaddr", "EXEC:'/app/main'"]

EXPOSE 9103/tcp
