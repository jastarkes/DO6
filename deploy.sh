#!/bin/bash

DEPLOY_USER="leakinri2"
DEPLOY_HOST="192.168.100.2"
DEPLOY_PORT="22"
DEPLOY_PATH="/usr/local/bin"
LOCAL_CAT="src/SimpleBashUtils/cat/s21_cat"
LOCAL_GREP="src/SimpleBashUtils/grep/s21_grep"

echo "Starting deploy..."

if [ ! -f "$LOCAL_CAT" ]; then
    echo "$LOCAL_CAT not found!"
    exit 1
fi

if [ ! -f "$LOCAL_GREP" ]; then
    echo "$LOCAL_GREP not found!"
    exit 1
fi

echo "SSH connection..."
if ! ssh -o ConnectTimeout=10 -o StrictHostKeyChecking=no -p "$DEPLOY_PORT" "$DEPLOY_USER@$DEPLOY_HOST" "echo 'SSH OK'"; then
    echo "Cannot connect to $DEPLOY_HOST:$DEPLOY_PORT"
    exit 1
fi

echo "Copying s21_cat..."
if ! scp -o StrictHostKeyChecking=no -P "$DEPLOY_PORT" "$LOCAL_CAT" "$DEPLOY_USER@$DEPLOY_HOST:/tmp/s21_cat"; then
    echo "Failed to copy s21_cat"
    exit 1
fi

echo "Copying s21_grep..."
if ! scp -o StrictHostKeyChecking=no -P "$DEPLOY_PORT" "$LOCAL_GREP" "$DEPLOY_USER@$DEPLOY_HOST:/tmp/s21_grep"; then
    echo "Failed to copy s21_grep"
    exit 1
fi

echo "Installing files to $DEPLOY_PATH..."
ssh -o StrictHostKeyChecking=no -p "$DEPLOY_PORT" "$DEPLOY_USER@$DEPLOY_HOST" << 'EOF'
    sudo mv /tmp/s21_cat /usr/local/bin/s21_cat
    sudo mv /tmp/s21_grep /usr/local/bin/s21_grep
    sudo chmod +x /usr/local/bin/s21_cat
    sudo chmod +x /usr/local/bin/s21_grep
    sudo chown root:root /usr/local/bin/s21_cat
    sudo chown root:root /usr/local/bin/s21_grep
EOF

if [ $? -eq 0 ]; then
    echo "Deploy completed!"
    
    echo "Installation verification..."
    ssh -o StrictHostKeyChecking=no -p "$DEPLOY_PORT" "$DEPLOY_USER@$DEPLOY_HOST" "ls -la /usr/local/bin/s21_*"
    
    echo "Testing s21_cat..."
    ssh -o StrictHostKeyChecking=no -p "$DEPLOY_PORT" "$DEPLOY_USER@$DEPLOY_HOST" "echo 'test' | s21_cat"
    
    echo "Testing s21_grep..."
    ssh -o StrictHostKeyChecking=no -p "$DEPLOY_PORT" "$DEPLOY_USER@$DEPLOY_HOST" "echo -e 'hello\nworld' | s21_grep hello"
else
    echo "Deploy failed"
    exit 1
fi
