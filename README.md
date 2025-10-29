flexSensorAligner
=================

Minimal README for the flexSensorAligner Geant4 example.

What this is
- Geant4-based detector simulation for flexible/bent silicon sensors.

Quick build (from repository root)
- mkdir -p geant4/build
- cd geant4/build
- cmake ..
- make -j

Run an example macro (from geant4/build):
- ./simulation ../run_bent_example.mac

Macro commands added
- /detector/setLayerBent <index> <0|1>        # mark layer as bent (1) or flat (0)
- /detector/setLayerBendRadius <index> <val><unit>  # set bend radius (e.g. "50 mm")
- /detector/setLayerArcLength <index> <val><unit>   # set arc length (e.g. "30 mm")
