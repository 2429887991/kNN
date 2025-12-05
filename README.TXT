WORKDIR iMEHP-kNN/openfhe-development-1.1.2
RUN mkdir build && cd build && \
    cmake .. && \
    make -j && \
    make install


WORKDIR iMEHP-kNN
RUN mkdir build && cd build && \
    cmake .. && \
    make -j 

WORKDIR iMEHP-kNN/build
RUN ./knn --data-size 128 --k 10 --predictions output.json