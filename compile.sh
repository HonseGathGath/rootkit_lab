#!/bin/bash

gcc -Wall -fPIC -shared -o rootkit.so rootkit.c -ldl
