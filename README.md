build : 
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j

run server :
./build/server/chat_server --port 5555

run clinet :
./build/client/chat_client

run tests : 
ctest --test-dir build --output-on-failure
