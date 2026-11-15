#Check for subcritical result using lapse above 0.75

while read -r line
do
    if [[ $line != \#* ]]
    then
        mon_split=( $line )
        eta=${mon_split[7]}
        t=${mon_split[0]}

        #Wait to t=2 before checking results
        if [[ 1 -eq "$(echo "$t > 2" | bc)" ]]
        then

            #Scientific Notation Check
            if [[ $eta = -*e* || $eta = *e-* ]]
            then
                eta=0
            elif [[ $eta = *e+* ]]
            then
                eta=1000
            fi

            if [[ 1 -eq "$(echo "$eta > 0.75" | bc)" ]]
            then
                echo 1
            fi
        fi
    fi
done < **/*.mon

echo 0