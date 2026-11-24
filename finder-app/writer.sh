#! /bin/sh

if [ "$#" -ne 2 ]; then
	echo "Error (1). The script expects 2 arguments: path to a file and the string to be written into the file."
	exit 1
else
	writefile="$1"
	writestr="$2"
	
	dirname=$(dirname $writefile)
	basename=$(basename $writefile)

	mkdir -p $dirname
	touch $writefile
	echo $writestr > $writefile
fi
