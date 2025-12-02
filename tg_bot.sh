#!/bin/bash

BOT_TOKEN="1"
CHAT_ID="11111111"

MESSAGE="Test SimpleBashUtils from CI/CD Pipeline
Status: $1
Time: $(date)"

curl -s -X POST "https://api.telegram.org/bot$BOT_TOKEN/sendMessage" \
    -d chat_id="$CHAT_ID" \
    -d text="$MESSAGE"

echo "Message sent!"
