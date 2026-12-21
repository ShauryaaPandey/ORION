cmake_minimum_required(VERSION 3.16)

project(ORION LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(include)

set(ORION_SOURCES
    src/DocumentLoader.cpp
    src/TextExtractor.cpp
    src/Tokenizer.cpp
    src/InvertedIndex.cpp
    src/QueryProcessor.cpp
    src/PhraseMatcher.cpp
    src/Ranker.cpp
    src/MaxHeap.cpp
    src/SearchEngine.cpp
)

add_library(orion_core ${ORION_SOURCES})

add_executable(orion src/main.cpp)
target_link_libraries(orion PRIVATE orion_core)

enable_testing()

function(add_orion_test test_name test_file)
    add_executable(${test_name} ${test_file})
    target_link_libraries(${test_name} PRIVATE orion_core)
    add_test(NAME ${test_name} COMMAND ${test_name})
endfunction()

add_orion_test(TokenizerTests tests/TokenizerTests.cpp)
add_orion_test(DocumentLoaderTests tests/DocumentLoaderTests.cpp)
add_orion_test(InvertedIndexTests tests/InvertedIndexTests.cpp)
add_orion_test(QueryProcessorTests tests/QueryProcessorTests.cpp)
add_orion_test(PhraseMatcherTests tests/PhraseMatcherTests.cpp)
add_orion_test(RankerTests tests/RankerTests.cpp)
add_orion_test(MaxHeapTests tests/MaxHeapTests.cpp)
add_orion_test(SearchEngineTests tests/SearchEngineTests.cpp)