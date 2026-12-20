#!/bin/bash
SERVER_IP=127.0.0.1

i=1
while  true
do
  ./bin/client $SERVER_IP $((${i} % 7 + 1)).txt
  i=$((i + 1))
  if [ $i -gt 7 ]; then
    i=1
  fi
done
wait