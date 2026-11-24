#! /bin/sh

if [ "$#" -ne 2 ]; then
	echo "Error (1). The script expects 2 arguments: path to a directory and the string to search for in the directory."
	exit 1
else
	filesdir="$1"
	searchstr="$2"
	if [ ! -d $filesdir ]; then
		echo "Error(1). The directory \"$filesdir\" does not exist"
		exit 1
	fi
	
	input=$(grep -Rc $searchstr $filesdir | cut -d: -f 2- | awk '$1 > 0 {print $1} $1 > 0 {sum+=$1} END {print sum}')  
	file_nbr=$(echo $(($(echo "$input" | wc -l) -1)))
	line_nbr=$(echo "$input" | tail -n 1)
	echo "The number of files are $file_nbr and the number of matching lines are $line_nbr"
fi
