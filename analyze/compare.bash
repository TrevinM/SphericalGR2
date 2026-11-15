cd /mnt/research/tbaumgar/Students/tmacomber/SphericalGR/test

#==========
#  INPUTS 
#==========

directories=( "RK_Final" "RK_Old" )
timestep="0005000"

#==========
#  CODE 
#==========

# Find Variables 
vars1=${directories[0]}/output/*_slice_*$timestep
vars2=${directories[1]}/output/*_slice_*$timestep
regex="${directories[0]}/output/(.+)_slice_.+"

i=0
for var in $vars1
do
    # echo $var
    if [[ $var =~ $regex ]]
    then
        name="${BASH_REMATCH[1]}"
        count="$(diff ${directories[0]}/output/$name\_slice_*$timestep ${directories[1]}/output/$name\_slice_*$timestep | wc -l)"
        echo $name: $count
    fi
done