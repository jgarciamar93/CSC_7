Battleship V12 — Jason Garcia
This archive has 20 .cpp / .h files. Add the .cpp files under Source Files and the .h files under Header Files.
Remove the old project sources first, especially Battleship_V11.cpp. Keep only one main() in the NetBeans project.
Preserve your existing BattleHistory.dat if desired; its binary record layout is unchanged.
Back up your previous revision before importing. Test with Clean and Build, then Run.

Terminal build (from the extracted directory):
g++ -std=c++11 *.cpp -o battleship
./battleship

GridImpl.h is an implementation header included by Grid.h. Add all three new headers (Grid.h, GridImpl.h, Range.h). Do not rename GridImpl.h to .cpp. Templates require visible definitions.

Documentation contains the updated draft checkoff and UML. Final Doxygen-generated documentation and procedural flowcharts remain to be completed.
