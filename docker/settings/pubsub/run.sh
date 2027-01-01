#!/usr/bin/env bash
set -e

gcloud beta emulators pubsub start --host-port 0.0.0.0:8085 &
pid=$!
sleep 10

curl --request PUT \
  http://localhost:8085/v1/projects/push/topics/notifications

curl --request PUT \
  --header 'Content-Type:application/json' \
  --data '
{
  "topic":"projects/push/topics/notifications",
  "filter":"attributes.sub=\"any\" OR NOT attributes:sub"
}' \
  http://localhost:8085/v1/projects/push/subscriptions/any

wait $pid