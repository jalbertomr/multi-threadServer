#!/bin/bash
SERVER_IP=$1

for i in {1..3}  # Adjust the range as needed
do
  ./clientMultiReq.sh $SERVER_IP &
done
wait