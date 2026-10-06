// ******************************************************************
// CheapoCAA rotator control page javascript functions
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2026. All Rights Reserved.
// ******************************************************************

function updateCameraBox( value ) {
    var absolutePosition = parseFloat(value) + absolutePositionOffset;
    document.getElementById("cameraBox").style.transform="rotate(-" + value + "deg)";
    document.getElementById("positionDegreesText").textContent = value + "\u00B0";
    document.getElementById("rawStepsText").textContent = absolutePosition.toFixed(2) + "\u00B0";
}

function orientRotatorBox() {
    var flipRotator = document.getElementById("flipRotatorBox").checked;
    var rotator = document.getElementById("rotator");
    var degreeText0 = document.getElementById("0DegreeText");
    var degreeText90 = document.getElementById("90DegreeText");
    var degreeText270 = document.getElementById("270DegreeText");
    var degreeText180 = document.getElementById("180DegreeText");
    var rawStepsText = document.getElementById("rawStepsText");
    var positionDegreesText = document.getElementById("positionDegreesText");

    if (flipRotator) {
        //console.log("Flip the rotator.")
        degreeText0.style.transform="matrix(-1, 0, 0, 1, 600, 0)";
        degreeText90.style.transform="matrix(-1, 0, 0, 1, 45, 0)";
        degreeText270.style.transform="matrix(-1, 0, 0, 1, 1155, 0)";
        degreeText180.style.transform="matrix(-1, 0, 0, 1, 600, 0)";
        rawStepsText.style.transform="matrix(-1, 0, 0, 1, 600, 0)";
        positionDegreesText.style.transform="matrix(-1, 0, 0, 1, 600, 0)";
        rotator.style.transform="matrix(-1, 0, 0, 1, 600, 0)";
    } else {
        //console.log("unFlip the rotator.")
        degreeText0.style.transform="matrix(1, 0, 0, 1, 0, 0)";
        degreeText90.style.transform="matrix(1, 0, 0, 1, 0, 0)";
        degreeText270.style.transform="matrix(1, 0, 0, 1, 0, 0)";
        degreeText180.style.transform="matrix(1, 0, 0, 1, 0, 0)";
        rawStepsText.style.transform="matrix(1, 0, 0, 1, 0, 0)";
        positionDegreesText.style.transform="matrix(1, 0, 0, 1, 0, 0)";
        rotator.style.transform="matrix(1, 0, 0, 1, 0, 0)";
    }
}

function updateAbsoluteOffset() {
    var absolutePosition = removeUnits(document.getElementById("RABPI").dataset.cdc);
    var rotatorPosDegrees = removeUnits(document.getElementById("RPOSI").dataset.cdc);
    
    absolutePositionOffset = absolutePosition - rotatorPosDegrees;
    //console.log("Absolute position offset: " + absolutePositionOffset);
}

function updateHAndWPointers() {
    if (!(rotatorIsHoming || rotatorIsMoving)) {
        var wrapPosition = document.getElementById("RWPS").dataset.cdc;
        var absolutePosition = removeUnits(document.getElementById("RABPI").dataset.cdc);
        //var rotatorPosDegrees = removeUnits(document.getElementById("RPOSI").dataset.cdc);
        var homePointerDegrees = 0 - removeUnits(document.getElementById("RABOH").dataset.cdc);
        var wrapPointerDegrees = 0;
        var activeZoneDegrees = removeUnits(document.getElementById("RACZH").dataset.cdc);
        var wrapZonePath = document.getElementById("wrapZone");

        if (homePointerDegrees < 0) {
            homePointerDegrees = 360 + homePointerDegrees;
        } else if (homePointerDegrees > 360) {
            homePointerDegrees = homePointerDegrees - 360;
        }
        // console.log("Absolute position: " + absolutePosition + ", rotatorPosDegrees: " + rotatorPosDegrees + ", homePointerDegrees: " + 
        //     homePointerDegrees + ", wrapPosition: " + wrapPosition + ", activeZoneDegrees: " + activeZoneDegrees);
        switch (wrapPosition) {
            case "0":
                wrapPointerDegrees = 0;
                break;
            case "1":
                wrapPointerDegrees = -90;
                break;
            case "2":
                wrapPointerDegrees = 180;
                break;
            case "3":
                wrapPointerDegrees = 90;
                break;
            default:
                console.log("Invalid wrap position type: " + wrapPosition);
                break;
        }

        wrapPointerDegrees = homePointerDegrees - wrapPointerDegrees;
        // console.log("Rotate homePointer: " + homePointerDegrees);
        // console.log("Rotate wrapPointer (homePointer - wrapPointer): " + wrapPointerDegrees);
        document.getElementById("homePointer").style.transform="rotate(" + (-1*homePointerDegrees) + "deg)";
        if (homePointerDegrees == wrapPointerDegrees) {
            document.getElementById("wrapPointer").style.transform="rotate(" + (-1*wrapPointerDegrees) + "deg) translate(0px,40px)";
        } else {
            document.getElementById("wrapPointer").style.transform="rotate(" + (-1*wrapPointerDegrees) + "deg)";
        }

        document.getElementById("rawStepsText").textContent = absolutePosition + "\u00B0";

        // Draw the wrap zone if active zone is less than 360 degrees
        if (activeZoneDegrees < 360) {
            var startPointx = (210 * Math.cos(((activeZoneDegrees/2)-90) * (Math.PI/180)));
            var startPointy = (210 * Math.sin(((activeZoneDegrees/2)-90) * (Math.PI/180)));
            wrapZonePath.setAttribute("d", "M" + (300-startPointx) + " " + (300-startPointy) + " A 210 210 0 0 1 " + (300+startPointx) + " " + (300-startPointy));
            wrapZonePath.setAttribute("stroke", "red");
            wrapZonePath.setAttribute("stroke-width", "30");
            wrapZonePath.setAttribute("fill", "none");
            wrapZonePath.setAttribute('transform', 'rotate(' + -1*wrapPointerDegrees + ' 300 300)')
        } else {
            var startPointx = (210 * Math.cos((((activeZoneDegrees-360)/2)-90) * (Math.PI/180)));
            var startPointy = (210 * Math.sin((((activeZoneDegrees-360)/2)-90) * (Math.PI/180)));
            wrapZonePath.setAttribute("d", "M" + (300-startPointx) + " " + (300+startPointy) + " A 210 210 0 0 1 " + (300+startPointx) + " " + (300+startPointy));
            wrapZonePath.setAttribute("stroke", "green");
            wrapZonePath.setAttribute("stroke-width", "30");
            wrapZonePath.setAttribute("fill", "none");
            wrapZonePath.setAttribute('transform', 'rotate(' + -1*wrapPointerDegrees + ' 300 300)')
        }
    }
}        

function displayMotorTemp( motorTemp ) {
    var tempTextElement = document.getElementById("motorTempDegrees");
    var dialIndicatorElement = document.getElementById("tempIndicator");
    var rotateBy = 0;

    if (motorTemp > -100) {
        dialIndicatorElement.setAttribute("stroke", "none");
        dialIndicatorElement.setAttribute("fill", "none");
        tempTextElement.textContent = motorTemp + "\u00B0C";

        if (motorTemp < 20) {
            rotateBy = -120;  // min
        } else if (motorTemp < 50) {
            rotateBy = (((motorTemp-20)/30) * 80) - 120;  // green
        } else if (motorTemp < 70) {
            rotateBy = (((motorTemp-50)/20) * 80) - 40;  // yellow
        } else if (motorTemp < 90) {
            rotateBy = (((motorTemp-70)/20) * 80) + 40;  // red
        } else {
            rotateBy = 120;
        }
        
        dialIndicatorElement.style= "transform-origin: 60px 550px; transform: rotate(" + rotateBy + "deg)";
        dialIndicatorElement.setAttribute("stroke", "black");
        dialIndicatorElement.setAttribute("fill", "black");
    } else {
        tempTextElement.textContent = "-NA-";
        dialIndicatorElement.setAttribute("stroke", "none");
        dialIndicatorElement.setAttribute("fill", "none");
    }

}

function updateMotorTemp()
{
    var motorTempCmd = "MTP";
    var xhr = new XMLHttpRequest();
    var txId = Math.random() * 1000; // Generate a random transaction ID
    xhr.open('POST', "/getvalue", true);
    xhr.setRequestHeader("Content-Type", "application/x-www-form-urlencoded");
    xhr.responseType = "json";
    xhr.onreadystatechange = () => {
        if (xhr.readyState === XMLHttpRequest.DONE && xhr.status === 200) {
            var jsonResponse = xhr.response;
            // console.log( txId + " JSON Response: ", jsonResponse);
            var itemId = Object.keys(jsonResponse)[0];
            if (itemId == motorTempCmd) {
                var value = Object.values(jsonResponse)[0];
                displayMotorTemp(removeUnits(value));
            } else {
                console.log("Motor temp check out of sync with other requests: " + itemId);
            }
        }
    };
    //console.log("Send motor temp POST request: " + txId);
    xhr.send("get=" + motorTempCmd);
    setTimeout(updateMotorTemp, 30000);
}


function homeRotator() {
    if (confirm("Confirm Home Rotator")) {
        var xhr = new XMLHttpRequest();
        xhr.open('POST', "/setvalue", true);
        xhr.setRequestHeader("Content-Type", "application/x-www-form-urlencoded");
        xhr.responseType = "json";
        xhr.onreadystatechange = () => {
            // Call a function when the state changes.
            if (xhr.readyState === XMLHttpRequest.DONE && xhr.status === 200) {
            refreshData();
            }
        };
        xhr.send("RHOM=NOW");
        rotatorIsHoming = true;
        document.getElementById('RHOM').disabled = true;
        document.getElementById("loader").style.display = "block";
        setTimeout(checkIfRotatorHoming, 1500);
    }
 }
function emergencyStop() {
    //if (confirm("Confirm STOP movement")) {
        var xhr = new XMLHttpRequest();
        xhr.open('POST', "/setvalue", true);
        xhr.setRequestHeader("Content-Type", "application/x-www-form-urlencoded");
        xhr.responseType = "json";
        xhr.onreadystatechange = () => {
            // Call a function when the state changes.
            if (xhr.readyState === XMLHttpRequest.DONE && xhr.status === 200) {
                eStopApplied = true;
                refreshData();
            }
        };
        xhr.send("RABM=NOW");
    //}
 }

var savedPosJson = {};
var savedPosInfo = [];
async function loadSavedPositions() {

    var response;
    var savedPosGoTo = document.getElementById("SSVDPOSS");
    var savedPosDelete = document.getElementById("DSVDPOSS");
    var currentRR = document.getElementById("RRS").dataset.cdc;
    var currentRHMT = document.getElementById("RHMTS").dataset.cdc;
    var currentRHMD = document.getElementById("RHMDS").dataset.cdc;
    var optionS;
    var optionD;

    document.getElementById("ASVDPOSI").value = "";
    document.getElementById("ASVDPOSX").disabled = true;
    document.getElementById("SSVDPOSX").disabled = true;
    document.getElementById("DSVDPOSX").disabled = true;
    blockReloadSavedPositions = false;
    reloadSavedPositions = false;

    document.getElementById("loader").style.display = "block";
    try {
      response = await fetch(`CCAASaved.json`);
      if (!response.ok) {
         savedPosJson = {};
         savedPosJson.SAVED = [];
         savedPosInfo = [];
         throw new Error(`Response status: ${response.status}`);
      } else {
         savedPosJson = await response.json();
         if (typeof savedPosJson.SAVED === 'undefined') {
            savedPosInfo = [];
         } else {
            // console.log("savedPosJson.SAVED.length: ", savedPosJson.SAVED.length);
            if (typeof savedPosJson.SAVED.length === 'undefined') {
              savedPosInfo = [];
            } else {
                savedPosInfo = savedPosJson.SAVED;
            }
         }
      }
    } catch (error) {
      console.error(error.message);
    }
    // If json file blank or incomplete setup the defaults for some items
   
    // console.log(response);
    // console.log(savedPosJson);
    // console.log(savedPosInfo);
    for (var i = savedPosGoTo.options.length-1; i >= 0; i--) {
      savedPosGoTo.remove(i);
    }
    for (var i = savedPosDelete.options.length-1; i >= 0; i--) {
      savedPosDelete.remove(i);
    }
    
    optionS = document.createElement("option");
    optionS.text = "Select Saved Position";
    optionS.value = 0;
    optionS.disabled = true;
    optionS.selected = true;
    savedPosGoTo.add(optionS, savedPosGoTo[0]);
    optionD = optionS.cloneNode(true);
    optionD.selected = true;
    savedPosDelete.add(optionD, savedPosDelete[0]);
    //savedPosDelete.add(option, savedPosDelete[0]);
    for (var i = 1; i <= savedPosInfo.length; i++) {
        optionS = document.createElement("option");
        optionS.text = savedPosInfo[i-1].NAME;
        optionS.value = i;
        savedPosDelete.add(optionS.cloneNode(true), savedPosDelete[i]);
        if ((savedPosInfo[i-1].RR != currentRR) || (savedPosInfo[i-1].RHMT != currentRHMT) || (savedPosInfo[i-1].RHMD != currentRHMD)) {
            optionS.disabled = true;
        }
        savedPosGoTo.add(optionS, savedPosGoTo[i]);
    }
    if (!(rotatorIsHoming || rotatorIsMoving)) {
        document.getElementById("loader").style.display = "none";
    }
}

function addSavedPosition() {
    var savedPosName = document.getElementById("ASVDPOSI").value;
    var currentRABP = document.getElementById("RABPI").dataset.cdc;
    var currentRPOS = document.getElementById("RPOSI").dataset.cdc;
    var currentRR = document.getElementById("RRS").dataset.cdc;
    var currentRHMT = document.getElementById("RHMTS").dataset.cdc;
    var currentRHMD = document.getElementById("RHMDS").dataset.cdc;
    var currentRHOS = document.getElementById("RHOSI").dataset.cdc;

    document.getElementById("ASVDPOSX").disabled = true;
    if (savedPosJson.SAVED.length >= 10) {
        alert("Maximum of 10 saved positions reached. Please delete a saved position before adding a new one.");
        return;
    }
    if (savedPosName == "") {
        alert("Please enter a name for the saved position.");
        return;
    }

    var newSavedPos = {};
    newSavedPos.NAME = savedPosName;
    newSavedPos.RABP = removeUnits(currentRABP);
    newSavedPos.RPOS = removeUnits(currentRPOS);
    newSavedPos.RR = currentRR;
    newSavedPos.RHMT = currentRHMT;
    newSavedPos.RHMD = currentRHMD;

    if (currentRHMT != "1") {
        newSavedPos.RHOS = 0;
    } else {
        newSavedPos.RHOS = currentRHOS;
    }

    savedPosJson.SAVED.push(newSavedPos);

    // console.log("New added Saved Pos: " + savedPosJson);
    document.getElementById("loader").style.display = "block";
    var xhr = new XMLHttpRequest();
    xhr.open("POST", "/setsavedpos", true);
    xhr.setRequestHeader("Content-Type", "application/x-www-form-urlencoded");
    xhr.onreadystatechange = function() {
        if (xhr.readyState == 4 && xhr.status == 200) {
            //console.log("Call loadSavedPositions");
            loadSavedPositions();
        }
    };
    xhr.send("savedpos=" + encodeForHTTP(JSON.stringify(savedPosJson)));
}
async function doSavedGoTo() {
    var savedPosGoTo = document.getElementById("SSVDPOSS");
    var index = savedPosGoTo.value;
    var rotatorOneDegreeInSteps = Number(document.getElementById("RSTRH").dataset.cdc/360.0);
    var currentRHOS = document.getElementById("RHOSI").dataset.cdc;
    
    const delay = (ms) => new Promise(resolve => setTimeout(resolve, ms));

    document.getElementById("SSVDPOSX").disabled = true;

    if (index == 0) {
        document.getElementById("SSVDPOSX").disabled = true;
        return;
    }
    // console.log("1 degree: " + rotatorOneDegreeInSteps + " steps, current RHOS: " + currentRHOS + " saved RHOS: " + savedPosInfo[index-1].RHOS);
    if (Math.abs(savedPosInfo[index-1].RHOS - currentRHOS) > rotatorOneDegreeInSteps) {
        if (!confirm("Current rotator home offset," + currentRHOS + 
                " steps, is more than 1 degree different from the saved position home offset," + 
                savedPosInfo[index-1].RHOS + " steps.\n\nDo you want to continue?")) {
            return;
        }
    }

    document.getElementById("loader").style.display = "block";

    blockReloadSavedPositions = true;
    reloadSavedPositions = false;
    document.getElementById("RABPI").value = savedPosInfo[index-1].RABP;
    sendValue("RABP");
    
    while (rotatorIsMoving) {
        await delay(250);
    }
    document.getElementById("loader").style.display = "block";

    blockReloadSavedPositions = true;
    reloadSavedPositions = false;
    document.getElementById("RPOSI").value = savedPosInfo[index-1].RPOS;
    sendValue("RPOS");
}
function doSavedDelete() {
    var savedPosDelete = document.getElementById("DSVDPOSS");
    var index = savedPosDelete.value;
    
    document.getElementById("DSVDPOSX").disabled = true;
    if (index == 0) {
        document.getElementById("DSVDPOSX").disabled = true;
        return;
    }
    document.getElementById("loader").style.display = "block";
    savedPosJson.SAVED.splice(index-1, 1);
    // console.log("Deleted Saved Pos: " + savedPosJson);
    var xhr = new XMLHttpRequest();
    xhr.open("POST", "/setsavedpos", true);
    xhr.setRequestHeader("Content-Type", "application/x-www-form-urlencoded");
    xhr.onreadystatechange = function() {
        if (xhr.readyState == 4 && xhr.status == 200) {
            //console.log("Call loadSavedPositions");
            loadSavedPositions();
        }
    };
    xhr.send("savedpos=" + encodeForHTTP(JSON.stringify(savedPosJson)));
}
