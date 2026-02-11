/Check vectorization, folder with its own makefile to check single files for vectorization
/graphics, the folder where the solution goes or whatever, 
/Plotting data, the folder that will take a timings.txt and provide mean, std and plots
/Testing_area this is where benchmarks happen, is run by test_times.sh script in main folder
	*make sure to update makefile within folder to reflect versions
	*the test_times.sh script can handle single or multiple test cases
		you just need to define the tuples with n_timesteps, versions, Ns as you want
	* timing results happens within each galsim_v.c version,
	* ... this means that they do not write final state to file
	* so for final solution you need to make sure they do, and to make sure the timer 
	* is removed