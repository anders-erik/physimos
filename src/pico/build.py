#!/usr/bin/env python3
import os

PROGRAMS = ["mainp_hello_world.cc", "mainp_keyboard.cc"]
PICOS = ["RP2040", "RP2350"]

# PROGRAM = PROGRAMS[0] # hello world
PROGRAM = PROGRAMS[1] # keyboard
PICO = "RP2350"



def build_pico():
    stored_dir = os.getcwd()
    os.chdir("./src/pico/pico_sdk")
    os.system("cmake -S . -B build")
    os.system("cmake --build build")
    print("Pico Build complete.")
    os.chdir(stored_dir)

def upload_pico():
    BUILD_FILE=f"./build/{PROGRAM.replace('.cc', '.uf2')}" # aaaaa
    MEDIA_DIR= f"/media/{os.getenv('USER')}/"
    PICO_DIR_NAME= "RPI-RP2/" if PICO == "RP2040" else "RP2350/"
    UPLOAD_PATH=f"{MEDIA_DIR}{PICO_DIR_NAME}"

    print(f"Uploading {BUILD_FILE} to {UPLOAD_PATH}")
    stored_dir = os.getcwd()
    os.chdir("./src/pico/pico_sdk")
    os.system(f"cp {BUILD_FILE} {UPLOAD_PATH}")
    os.chdir(stored_dir)
    print("Upload complete.")



build_pico()
upload_pico()




