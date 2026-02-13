#!/bin/bash

# reference folder
input_folder="./input_data"
out_folder="./Testing_arena"

out_file="./result.gal"

# Do graphics on, and then
# Filenames, circles_N_2.gal, circles_N_4.gal, sun_and_planet_N_2.gal, sun_and_planets_N_3.gal, sun_and_planet_N_4.gal,
# arguments to file goes like this ./galsim_v4 N filename nsteps delta_t graphics

steps=1000
N=2
input_file="${input_folder}/circles_N_2.gal"
"${out_folder}/galsim_v7" "$N" "$input_file" "$steps" 0.00001 1

N=4
input_file="${input_folder}/circles_N_4.gal"
"${out_folder}/galsim_v7" "$N" "$input_file" "$steps" 0.00001 1

N=2
input_file="${input_folder}/sun_and_planet_N_2.gal"
"${out_folder}/galsim_v7" "$N" "$input_file" "$steps" 0.00001 1

N=3
input_file="${input_folder}/sun_and_planets_N_3.gal"
"${out_folder}/galsim_v7" "$N" "$input_file" "$steps" 0.00001 1

N=4
input_file="${input_folder}/sun_and_planets_N_4.gal"
"${out_folder}/galsim_v7" "$N" "$input_file" "$steps" 0.00001 1