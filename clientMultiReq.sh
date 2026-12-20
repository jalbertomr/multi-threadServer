#!/bin/bash
SERVER_IP=127.0.0.1

for i in {1..500}  # Adjust the range as needed
do
  ./bin/client $SERVER_IP $((${i} % 7 + 1)).txt &
done
wait