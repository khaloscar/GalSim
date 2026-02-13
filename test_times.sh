#!/bin/bash

# reference folder
input_folder="./input_data"
out_folder="./Testing_arena"

# N 值列表
Ns=(10 100 500 1000 2000 5000 10000)
Ns=(10 100 500 1000 2000 5000)
Ns=(10 20 50 70 100 200 500 700 1000 2000 5000 7000 10000)
Ns=(3000)
versions=("v0" "v1" "v3" "v4")
versions=("v4")
time_steps=(10 100 200 500 1000 1500 2000 3000)
time_steps=(1000)

make -C "$out_folder" clean
make -C "$out_folder"

for version in "${versions[@]}"; do
    for N in "${Ns[@]}"; do
        input_file="${input_folder}/ellipse_N_$(printf "%05d" $N).gal"
        for n_timesteps in "${time_steps[@]}"; do
            echo Timing version "$version" for "$N" particles and "$n_timesteps" time-steps
            for ((_i=0; _i<5; _i++)); do
                "${out_folder}/galsim_${version}" "$N" "$input_file" "$n_timesteps" 0.00001 0 "$version"
            done
        done
    done
done

make -C "$out_folder" clean