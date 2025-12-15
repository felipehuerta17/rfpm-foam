/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | www.openfoam.com
     \\/     M anipulation  |
-------------------------------------------------------------------------------
    Copyright (C) 2019-2021 OpenCFD Ltd.
    Copyright (C) YEAR AUTHOR, AFFILIATION
-------------------------------------------------------------------------------
License
    This file is part of OpenFOAM.

    OpenFOAM is free software: you can redistribute it and/or modify it
    under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    OpenFOAM is distributed in the hope that it will be useful, but WITHOUT
    ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
    FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
    for more details.

    You should have received a copy of the GNU General Public License
    along with OpenFOAM.  If not, see <http://www.gnu.org/licenses/>.

\*---------------------------------------------------------------------------*/

#include "functionObjectTemplate.H"
#define namespaceFoam  // Suppress <using namespace Foam;>
#include "fvCFD.H"
#include "unitConversion.H"
#include "addToRunTimeSelectionTable.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

defineTypeNameAndDebug(outlet_UzA_avgFunctionObject, 0);

addRemovableToRunTimeSelectionTable
(
    functionObject,
    outlet_UzA_avgFunctionObject,
    dictionary
);


// * * * * * * * * * * * * * * * Global Functions  * * * * * * * * * * * * * //

// dynamicCode:
// SHA1 = cf4631c25ad49667a51385af26c92b071dd6935d
//
// unique function name that can be checked if the correct library version
// has been loaded
extern "C" void outlet_UzA_avg_cf4631c25ad49667a51385af26c92b071dd6935d(bool load)
{
    if (load)
    {
        // Code that can be explicitly executed after loading
    }
    else
    {
        // Code that can be explicitly executed before unloading
    }
}


// * * * * * * * * * * * * * * * Local Functions * * * * * * * * * * * * * * //

//{{{ begin localCode

//}}} end localCode

} // End namespace Foam


// * * * * * * * * * * * * * Private Member Functions  * * * * * * * * * * * //

const Foam::fvMesh&
Foam::outlet_UzA_avgFunctionObject::mesh() const
{
    return refCast<const fvMesh>(obr_);
}


// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

Foam::
outlet_UzA_avgFunctionObject::
outlet_UzA_avgFunctionObject
(
    const word& name,
    const Time& runTime,
    const dictionary& dict
)
:
    functionObjects::regionFunctionObject(name, runTime, dict)
{
    read(dict);
}


// * * * * * * * * * * * * * * * * Destructor  * * * * * * * * * * * * * * * //

Foam::
outlet_UzA_avgFunctionObject::
~outlet_UzA_avgFunctionObject()
{}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

bool
Foam::
outlet_UzA_avgFunctionObject::read(const dictionary& dict)
{
    if (false)
    {
        printMessage("read outlet_UzA_avg");
    }

//{{{ begin code
    
//}}} end code

    return true;
}


bool
Foam::
outlet_UzA_avgFunctionObject::execute()
{
    if (false)
    {
        printMessage("execute outlet_UzA_avg");
    }

//{{{ begin code
    
//}}} end code

    return true;
}


bool
Foam::
outlet_UzA_avgFunctionObject::write()
{
    if (false)
    {
        printMessage("write outlet_UzA_avg");
    }

//{{{ begin code
    #line 83 "/home/felipe/paper_repo/rfpm-foam/cases/case1_square/sq_nu_mid_K1E-7_SOC100_eps094/system/controlDict.functions.outlet_UzA_avg"
const fvMesh& mesh = refCast<const fvMesh>(obr_);
        const Time& runTime = mesh.time();

        // Fields
        const volVectorField& U = obr_.lookupObject<volVectorField>("U");
        const volScalarField& A = obr_.lookupObject<volScalarField>("A");

        // Patch inlet
        const word patchName_i("inlet");
        const label pid_i = mesh.boundaryMesh().findPatchID(patchName_i);

        // Patch outlet
        const word patchName_o("outlet");
        const label pid_o = mesh.boundaryMesh().findPatchID(patchName_o);

        if (pid_i < 0)
        {
            Info<< "Patch '" << patchName_i << "' not found." << nl;
            return false;  // bool-returning execute() in 2406
        }

        if (pid_o < 0)
        {
            Info<< "outlet_UzA_avg: Patch '" << patchName_o << "' not found." << nl;
            return false;  // bool-returning execute() in 2406
        }


        // Patch fields - not ready to be multiplied

        // Outlet
        const fvPatchVectorField& Up = U.boundaryField()[pid_o];
        const fvPatchScalarField&  Ap = A.boundaryField()[pid_o];

        // Inlet
        const fvPatchVectorField& Up_inlet = U.boundaryField()[pid_i];
        const fvPatchScalarField&  Ap_inlet = A.boundaryField()[pid_i];

        // Patch face areas and magnitudes
        const surfaceVectorField& Sf = mesh.Sf();
        const vectorField& Sfp_outlet  = Sf.boundaryField()[pid_o];
        const vectorField& Sfp_inlet  = Sf.boundaryField()[pid_i];
        const scalarField magSfp_outlet = mag(Sfp_outlet);
        const scalarField magSfp_inlet = mag(Sfp_inlet);

        // Area-weighted average of Uz*A on the patch
        const scalarField Uz = Up.component(vector::Z);
        const scalarField Uz_inlet = Up_inlet.component(vector::Z);

        // scalarField from the patch values
            const scalarField& Avals_outlet = static_cast<const scalarField&>(Ap);
            const scalarField& Avals_inlet = static_cast<const scalarField&>(Ap_inlet);

        // A-weighted average of Uz on the patch outlet
        const scalar denom_outlet = gSum(magSfp_outlet);
        const scalar numer = gSum( (Uz * Avals_outlet) * magSfp_outlet);
        const scalar avg_outlet   = (denom_outlet > SMALL) ? numer/denom_outlet : 0.0;

        // A-weighted average of Uz on the patch inlet
        const scalar denom_inlet = gSum(magSfp_inlet);
        const scalar numer_inlet = gSum( (Uz_inlet * Avals_inlet) * magSfp_inlet );
        const scalar avg_inlet   = (denom_inlet > SMALL) ? numer_inlet/denom_inlet : 0.0;

        // NEW: area-weighted average concentration at outlet
        const scalar numer_c_outlet = gSum( Avals_outlet * magSfp_outlet );

        // Average concentration hardcoded to 20161.29 for 1000 mol m^-3 base
        const scalar c_avg  = (denom_outlet > SMALL) ? 20161.29 * numer_c_outlet/denom_outlet : 0.0;

            // Conversion X = 1 - avg_out/avg_in
        scalar X = 0.0;
        if (mag(avg_inlet) > VSMALL)
        {
            X = 1.0 - avg_outlet/avg_inlet;
        }
        else
        {
            Info<< "Warning: avg_inlet ~ 0 at t=" << runTime.timeName()
                << "; setting X=0 to avoid divide-by-zero." << nl;
            X = 0.0;
        }

    // Console
        Info<< "outlet_UzA_avg = " << avg_outlet << " at t = " << runTime.timeName() << nl;
        Info<< "inlet_UzA_avg = " << avg_inlet << " at t = " << runTime.timeName() << nl;
        Info<< "----------------------------------------" << nl;
        
    // ---- Only master writes & prints (prevents N duplicate rows) ----
    if (!Pstream::master())
    {
        return true;
    }

    // Start from parent of current time directory:
    //   serial:     <base>/<time>          -> parent = <base>
    //   parallel:   <base>/processorN/<time> -> parent = <base>/processorN
    fileName baseDir = mesh.time().path().path();

    // Walk up until we find the real case root (the one that contains "system/")
    while (!Foam::isDir(baseDir/"system") && baseDir != baseDir.path())
    {
        baseDir = baseDir.path();
    }

    // Now baseDir == <base case>
    const fileName ppDir  = baseDir/"postProcessing";
    const fileName outDir = ppDir/"UzA_inlet_outlet_X";

    mkDir(ppDir);
    mkDir(outDir);

    const fileName fpath = outDir/"UzA_inlet_outlet_X.csv";

    // Open in append mode always
    std::ofstream os(fpath.c_str(), std::ios_base::out | std::ios_base::app);

    // Write header only if file is new or empty
    if (!Foam::isFile(fpath) || Foam::fileSize(fpath) == 0)
    {
        os << "time,avg_inlet,avg_outlet,X,c_avg\n";
    }

    // Append row
    os << std::setprecision(10) << mesh.time().value() << ","
    << std::setprecision(10) << avg_inlet  << ","
    << std::setprecision(10) << avg_outlet << ","
    << std::setprecision(10) << X          << ","
    << std::setprecision(10) << c_avg      << "\n";
    os.flush();
    return true;
//}}} end code

    return true;
}


bool
Foam::
outlet_UzA_avgFunctionObject::end()
{
    if (false)
    {
        printMessage("end outlet_UzA_avg");
    }

//{{{ begin code
    
//}}} end code

    return true;
}


// ************************************************************************* //

