CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall
TARGET   = geox.exe

SRCS = main.cpp \
       utils/DataGenerator.cpp \
       core/Trie.cpp \
       core/SuffixArray.cpp \
       core/KDTree.cpp \
       core/Quadtree.cpp \
       core/SegmentTree.cpp \
       core/FibonacciHeap.cpp \
       core/BinaryHeap.cpp \
       core/AVLTree.cpp \
       core/SkipList.cpp \
       core/UnionFind.cpp \
       engine/Dispatcher.cpp \
       engine/BenchmarkRunner.cpp

all:
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)
	@echo "Build complete: $(TARGET)"

clean:
	del /Q $(TARGET) 2>nul || rm -f $(TARGET)
