# base image
FROM debian:bookworm-slim

# working directory
WORKDIR /usr/src/app

# install build tools
RUN apt-get update && apt-get install -y build-essential && rm -rf /var/lib/apt/lists/*

# copy source files
COPY lab7.cpp lab7.h ./

# build 
RUN g++ -std=c++17 -O2 -o lab7 lab7.cpp

# run the executable
CMD ["./lab7"]
