### RFPM-FOAM

RFPM-FOAM is a suite of OpenFOAM cases and solvers
applicable to reactive liquid phase flow in porous media.

- 3-D simulation of **flow in a rectangular channel** characteristic of a flow-by reactor 
using the Darcy-Forcheimer model in the porous region, the Navier-Stokes equation in the channel and the advection-diffusion-reaction equation in both domains. A first order reaction is implemented in solvers/brinkmanPisoFoam/YEqn.H

- Mesh of a **channel electrode**

- Tested in OpenFOAM-v2306

### Requirements
* OpenFOAM > v2306 

### Installation instructions
* Clone the repository
* In a terminal with the OpenFOAM bashrc sourced, navigate to solvers.
* Perform wmake to compile brinkmanPisoFoam.C
* A successful compilation will show no errors and `brinkmanPisoFoam` will appear as an executable command in any terminal with the OpenFOAM bashrc sourced.

### Execution instructions
* Navigate to any case directory in the cases folder. For example, to access the Case 1 directory perform:

`cd cases/case1_square/sq_nu_mid_K1E-7_SOC100_eps094/`

* Perform ./Allrun to execute the first second of the simulation
* Modify system/controlDict to extend the maxCo to 0.5, and the time to 60 s
* Finalise simulation.

### postProcessing
* In the folder cases/paraview, a number of paraview states are found that are pre-configured to visualise relevant concentration and velocity profiles.

Authors
- Catalina Pino - Research Associate in Flow Battery Modelling at Imperial College London.
- Felipe Huerta - Assistant Professor at Pontificia Universidad Católica de Chile.