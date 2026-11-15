# Check for supercritical result using lapse below 0.1

cd ../test/CRIT_ODEq/old_1/iteration_10/4.760158553

curve_max=0
t_max=0

while read -r line
do
    if [[ $line != \#* ]]
    then
        mon_split=( $line )
        t=${mon_split[0]}

        #Skip regridding entries
        if [[ 1 -eq "$(echo "$t - $t_m < 0.01" | bc )" ]]
        then
            continue
        fi

        eta=${mon_split[7]}

        #Scientific Notation Check
        if [[ $eta = -*e* || $eta = *e-* ]]
        then
            eta=0
        elif [[ $eta = *e+* ]]
        then
            eta=1000
        fi

        #Wait to t=2 before monitoring lapse
        if [[ 1 -eq "$(echo "$t > 3" | bc)" ]]
        then

            #If lapse gets too high, not supercritical
            if [[ 1 -eq "$(echo "$eta > 0.35" | bc)" ]]
            then
                echo 0
                exit
            fi
    
            #If it drops too quickly, don't want it
            curve="$(echo "scale=10;(2*$eta - 5*$eta_m + 4*$eta_mm - $eta_mmm)" | bc)"
            # curve="$(echo "scale=10;($eta_mm - (2*$eta_m) + $eta)" | bc)"

            if [[ 1 -eq "$(echo "$curve < -0.1" | bc)" ]]
            then
                echo 2
                exit 0
            fi
        fi

        t_m=$t
        eta_mmm=$eta_mm
        eta_mm=$eta_m
        eta_m=$eta
        
    fi

done < **/*.mon


if [[ 1 -eq "$(echo "$eta < 0.1" | bc)" ]]
then
    echo 1
else
    echo 0
fi
