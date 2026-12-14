#!/usr/bin/env bash

read -p "Qual pasta você deseja escanear? " pasta
ncdu $pasta
echo "Terminado"