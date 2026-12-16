# S - Standalone
# AU - AudioUnit

if [[ $1 == "-S" ]]; then
	cmake -B build
	cmake --build build --target Distortion_Standalone --config Release
	echo "Built project as Standalone ✅"
elif [[ $1 == "-AU" ]]; then
	cmake -B build
	cmake --build build --target Distortion_AU --config Release
	echo "Built project as AU ✅"
elif [[ $1 == "-notarg" ]]; then
	cmake -B build
else
	echo "Build needs to be S(Standalone) or AU(AudioUnit)"
fi
