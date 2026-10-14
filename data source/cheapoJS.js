// ******************************************************************
// CheapoCAA shared javascript functions
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2026. All Rights Reserved.
// ******************************************************************

var modeCount = 0;
var outstandingQueries = 0;
var refreshCount = 0;
var rotatorIsMoving = false;
var rotatorIsHoming = false;
var homeButtonPresent = false;
var rotatorInConfigureMode = false;
var savedPositionsExist = false;
var reloadSavedPositions = false;
var blockReloadSavedPositions = true;
var absolutePositionOffset = 0.0;
var eStopApplied = false;

// ----------------------------------------------------------------------------
// Initialization
// ----------------------------------------------------------------------------

window.addEventListener('load', onLoad);

function onLoad(event) {
    var homingElement = document.getElementById("RHMGH");
    var movingElement = document.getElementById("RMVGH");
    var flipRotatorElement = document.getElementById("flipRotatorBox");  
    var savedPosElement = document.getElementById("SSVDPOSS");
    var warnCalibrationMode = document.getElementById("rotatorModeWarning");
    //var cameraBox = document.getElementById("cameraBox")
    if (document.getElementById("RHOM")) {
        homeButtonPresent = true;
    }
    if (document.getElementById("loader")) {
        document.getElementById("loader").style.display = "block";
    }
    document.addEventListener('keydown', function (event) {
        if (event.ctrlKey && (event.key === 'z')) {
            initButtons();
        }
    });  
    
    if (flipRotatorElement) {
        const flipSetting = localStorage.getItem("flipRotator");

        if (flipSetting) {
            if (flipSetting == "yes") {
                flipRotatorElement.checked = true;
                orientRotatorBox();
            } else {
                flipRotatorElement.checked = false;
            }
        }
        flipRotatorElement.addEventListener('change', function() {
            var flipped = document.getElementById("flipRotatorBox").checked;

            if (flipped) {
                localStorage.setItem("flipRotator", "yes");
            } else {
                localStorage.setItem("flipRotator", "no");
            }
            orientRotatorBox();
        });
        // Update the Home and Wrap pointers
        updateAbsoluteOffset();
        updateHAndWPointers();
        // if flip is present then Motor temp is possibly present
        if (document.getElementById("MTPPH").dataset.cdc < 0) {
            // Hide the temperature gauge
            document.getElementById("tempGauge").style = "display: none;";
        } else {
            var motorTemp = removeUnits(document.getElementById("MTPH").dataset.cdc);
            
            displayMotorTemp(motorTemp);
            setTimeout(updateMotorTemp(), 30000);
        }
        // => Check
        // if flip is present then must be on the Rotator Controls page
        // set warning for Rotator Mode if needed
        //if (document.getElementById("RTMDH").dataset.cdc != "1") {
        //    document.getElementById("modeWarning").style = "display: none;";
        //}
    }
    if (homingElement && movingElement) {
        if (homingElement.dataset.cdc == "1") {
            document.getElementById("loader").style.display = "block";  
            rotatorIsHoming = true;
            setTimeout(checkIfRotatorHoming, 1500);
            
        } else if (movingElement.dataset.cdc == "1") {
            document.getElementById("loader").style.display = "block";
            rotatorIsMoving = true;
            setTimeout(checkIfRotatorMoving, 1500);
        }
    } 
    if (savedPosElement) {
        savedPositionsExist = true;
        document.getElementById("ASVDPOSI").addEventListener("input", function () { 
            document.getElementById("ASVDPOSX").disabled = false;});
        document.getElementById("SSVDPOSS").addEventListener("change", function () { 
            document.getElementById("SSVDPOSX").disabled = false;});
        document.getElementById("DSVDPOSS").addEventListener("change", function () { 
            document.getElementById("DSVDPOSX").disabled = false;});  
        document.getElementById("ASVDPOSX").addEventListener("click", function () { addSavedPosition(); });
        document.getElementById("SSVDPOSX").addEventListener("click", function () { doSavedGoTo(); });
        document.getElementById("DSVDPOSX").addEventListener("click", function () { doSavedDelete(); });
        loadSavedPositions();
    }
    if (warnCalibrationMode) {
        var rotatorMode = document.getElementById("RTMDH");
        if (rotatorMode.dataset.cdc == "1") {
            warnCalibrationMode.classList.remove("hidden");
            document.getElementById("RHOM").textContent = "Calibrate";
            document.getElementById("RABP").textContent = "Update";
        }
    }
    if (document.getElementById("loader")) {
        document.getElementById("loader").style.display = "block";
        initButtons();
    }
}

function convertHTML(str) {
    const symbols = {
        "&amp;" : "&",
        "&lt;" : "<",
        "&gt;" : ">",
        "&quot;" : "\"",
        "&apos;" : "'",
        "&deg;" : '\u00B0',
        "&percnt;" : "%",
        "&commat;" : "@"
    };
    let newStr = str;
    let startStr = str;
    for (const symbol in symbols) {
      if (startStr.indexOf(symbol) >= 0) {
        newStr = startStr.replaceAll(symbol, symbols[symbol]);
        startStr = newStr;
      }
    }
     return newStr;
  }

  function encodeForHTTP(str) {
    const symbols = {
        "%" : "%25",
        "&" : "%26",
        "<" : "%3C",
        ">" : "%3E",
        "?" : "%3F",
        "@" : "%40",
        "$" : "%24",
        "+" : "%2B",
        "#" : "%23"
    };
    let newStr = str;
    let startStr = str;
    //console.log("In string: " + str);
    for (const symbol in symbols) {
      if (startStr.indexOf(symbol) >= 0) {
        newStr = startStr.replaceAll(symbol, symbols[symbol]);
        startStr = newStr; 
      }
    }
     return newStr;
  }

  function removeUnits( str ) {
    const units = { 0 : '\u00B0', 1 : "%", 2 : "min", 3 : "msec", 4 : "sec", 5 : "&" };
    let newStr = str;
    for ( j = 0; j <= 5; j++) {
        var i = str.indexOf(units[j]);
      if ( i >= 0 ) {
        newStr = str.substr(0, i);
        j = 6;
      }
    }
     return newStr;
  }

// ----------------------------------------------------------------------------
// Button handling
// ----------------------------------------------------------------------------

// Send HTTP request to update the value for the itemId element
function updateValue( itemId ) {
   // var itemId = item.id;
    if (itemId.endsWith("X")) {
        return;  // Ignore the X buttons
    }
    var xhr = new XMLHttpRequest();
    xhr.open('POST', "/getvalue", true);
    xhr.setRequestHeader("Content-Type", "application/x-www-form-urlencoded");
    xhr.responseType = "json";
    xhr.onreadystatechange = () => {
        if (xhr.readyState === XMLHttpRequest.DONE && xhr.status === 200) {
            var jsonResponse = xhr.response;
            //console.log("JSON Response: ", jsonResponse);
            var itemId = Object.keys(jsonResponse)[0];
            var inputId = itemId + "I";
            var selectId = itemId + "S";
            var hiddenId = itemId + "H";
            var value = Object.values(jsonResponse)[0];

            if (document.getElementById(inputId)) {
                if (document.getElementById(inputId).type == "number") {
                    document.getElementById(inputId).dataset.cdc = value;
                }
                else
                    document.getElementById(inputId).dataset.cdc = convertHTML(value);
            } else if (document.getElementById(selectId)) {
                document.getElementById(selectId).dataset.cdc = value;
            } else if (document.getElementById(hiddenId)) {
                if (document.getElementById(hiddenId).type == "number") {
                    document.getElementById(hiddenId).dataset.cdc = value;
                }
                else
                    document.getElementById(hiddenId).dataset.cdc = convertHTML(value);
            } else {
                console.log("No Input, Select, or Hidden found for: " + itemId);
            }
            refreshCount = refreshCount -1;

            if (refreshCount<=0) {
                refreshCount = 0;
                if (document.getElementById("RPOSI")) {
                    updateHAndWPointers();
                    if (!(rotatorIsHoming || rotatorIsMoving)) {
                        updateAbsoluteOffset();
                    }
                }
                initButtons();
            }
        }
    };
    xhr.send("get=" + itemId);
    refreshCount = refreshCount + 1;
}

// refresh the data for all inputs with cbtn class buttons or hidden values
function refreshData() {
    //console.log("***Refresh Data***");
    var allHidden = [...document.getElementsByClassName("hiddenValue")];
    var allcButtons = [...document.getElementsByClassName("cbtn")];
    // console.log(allcButtons);
    allcButtons.forEach( function(element){updateValue(element.id);} );
    allHidden.forEach( function(element){updateValue(element.id.slice(0, -1));} );
    if (eStopApplied) {
        document.getElementById("eStopNotification").classList.remove("hidden");
    } 
}

function checkIfRotatorMoving() {
    var isMovingCmd = "RMVG";
    var xhr = new XMLHttpRequest();
    var txId = Math.random() * 1000; // Generate a random transaction ID
    // console.log("Checking if rotator is moving: " + txId);
    xhr.open('POST', "/getvalue", true);
    xhr.setRequestHeader("Content-Type", "application/x-www-form-urlencoded");
    xhr.responseType = "json";
    xhr.onreadystatechange = () => {
        if (xhr.readyState === XMLHttpRequest.DONE && xhr.status === 200) {
            var jsonResponse = xhr.response;
            //console.log( txId + " JSON Response: ", jsonResponse);
            var itemId = Object.keys(jsonResponse)[0];
            if (itemId == isMovingCmd) {
                var value = Object.values(jsonResponse)[0];
                if (value == "1") {
                    rotatorIsMoving = true;
                    // console.log("Rotator is moving: " + txId);
                    setTimeout(updateRotatorPosition, 1500);
                } else {
                    rotatorIsMoving = false;
                    // console.log("Rotator is no longer moving: " + txId);
                    restoreInput();
                    refreshData();
                }
            } else {
                console.log("Rotator moving check out of sync with other requests: " + itemId);
            }
        }
    };
    //console.log("Send is movinging POST request: " + txId);
    xhr.send("get=" + isMovingCmd);
}

function checkIfRotatorHoming() {
    var xhr = new XMLHttpRequest();
    var txId = Math.random() * 1000; // Generate a random transaction ID
    xhr.open('POST', "/getvalue", true);
    xhr.setRequestHeader("Content-Type", "application/x-www-form-urlencoded");
    xhr.responseType = "json";
    xhr.onreadystatechange = () => {
        if (xhr.readyState === XMLHttpRequest.DONE && xhr.status === 200) {
            var jsonResponse = xhr.response;
            //console.log( txId + " JSON Response: ", jsonResponse);
            var itemId = Object.keys(jsonResponse)[0];
            if (itemId == "RHMG") {
                var value = Object.values(jsonResponse)[0];
                if (value == "1") {
                    rotatorIsHoming = true;
                    setTimeout(checkIfRotatorHoming, 1500);
                } else {
                    rotatorIsHoming = false;
                    if (homeButtonPresent) {
                        document.getElementById('RHOM').disabled = false;
                    }
                    reloadSavedPositions = savedPositionsExist;
                    restoreInput();
                    refreshData();
                }
            } else {
                console.log("Rotator homing check out of sync with other requests: " + itemId);
            }
        }
    };
    //console.log("Send is homing get request: " + txId);
    xhr.send("get=RHMG");
}

function updateRotatorPosition() {
    var itemId = "RPOS";
    var xhr = new XMLHttpRequest();
    var txId = Math.random() * 1000; // Generate a random transaction ID
    if (!document.getElementById("RPOS")) {
        checkIfRotatorMoving();
        return;
    }
    xhr.open('POST', "/getvalue", true);
    xhr.setRequestHeader("Content-Type", "application/x-www-form-urlencoded");
    xhr.responseType = "json";
    xhr.onreadystatechange = () => {
        if (xhr.readyState === XMLHttpRequest.DONE && xhr.status === 200) {
            var jsonResponse = xhr.response;
            //console.log( txId + " JSON Response: ", jsonResponse);
            var itemId = Object.keys(jsonResponse)[0];
            if (itemId == "RPOS") {
                var inputId = itemId + "I";
                var value = Object.values(jsonResponse)[0];
                var absolutePosition = parseFloat(removeUnits(value)) + absolutePositionOffset;
                document.getElementById(inputId).dataset.cdc = value;
                document.getElementById(inputId).value = removeUnits(value);
                document.getElementById("RABPI").value = absolutePosition.toFixed(2);
                updateCameraBox(removeUnits(value));
                checkIfRotatorMoving();
            } else {
                console.log("Rotator position update out of sync with other requests: " + itemId);
            }
        }
    };
    //console.log("Send rotator position POST request: " + txId);
    xhr.send("get=" + itemId);
}

// send item value to server, disable button and set button action
function sendValue( itemId ) {
    var inputId = itemId + "I";
    var selectId = itemId + "S";
    var value;
    
    if (eStopApplied){
        eStopApplied = false;
        if (!document.getElementById("eStopNotification").classList.contains("hidden")) {
            document.getElementById("eStopNotification").classList.add("hidden");
        }
    }

    if (itemId.endsWith("X")) {
        return;  // Ignore the X buttons
    }

    // display the loading spinner
    document.getElementById("loader").style.display = "block";

    if (document.getElementById(inputId)) {
        value = document.getElementById(inputId).value;
    } else if (document.getElementById(selectId)) {
        value = document.getElementById(selectId).value;
    } else {
        console.log("No Input or Select found for: " + itemId);
        return;
    }

    var xhr = new XMLHttpRequest();
    xhr.open('POST', "/setvalue", true);
    xhr.setRequestHeader("Content-Type", "application/x-www-form-urlencoded");
    xhr.responseType = "json";
    xhr.onreadystatechange = () => {
        // Call a function when the state changes.
        if (xhr.readyState === XMLHttpRequest.DONE && xhr.status === 200) {
            if (!(rotatorIsHoming || rotatorIsMoving)) {
                refreshData();
            }
        }
      };
    xhr.send(itemId + "=" + encodeForHTTP(value));
    // console.log("Sending: " + itemId + "=" + encodeForHTTP(value));
    document.getElementById(itemId).disabled = true;

    if ((itemId == "RGTP") || (itemId == "RABP")) {
        // Set timer to update the rotator position every 1500 msec until movement stops
        let newGotoPosition = parseFloat(value);
        if ((newGotoPosition >= -360.0) && (newGotoPosition <= 360.0)) {
            blockInput();
            setTimeout(updateRotatorPosition, 1500);
            rotatorIsMoving = true;
        }
    }
    if (itemId == "RRST") {
        let newSteps = parseInt(value);
        if (newSteps >= 0) {
            blockInput();
            setTimeout(updateRotatorPosition, 1500);
            rotatorIsMoving = true;
        }
    }
    if (!blockReloadSavedPositions) {
        if ((rotatorIsMoving) || (itemId == "RR") || (itemId == "RHMT") || (itemId == "RHMD")) {
            reloadSavedPositions = true;
        }
    } else {
        blockReloadSavedPositions = !savedPositionsExist;
    }
    return;
}

// update item value from dataset.cdc, enable update button and set button action
function setChangeItem( item ) {
    var itemId = item.id;
    var inputId = itemId + "I";
    var selectId = itemId + "S";
    
    if (itemId.endsWith("X")) {
        return;  // Ignore the X buttons
    }
    // console.log(itemId + " - " + inputId );
    item.disabled = true;
    //item.onclick = "sendValue(" + itemId + ");";

    if (document.getElementById(inputId)) {
        var element = document.getElementById(inputId);
        element.oninput = (event) => { 
                    document.getElementById(itemId).disabled = false;
                    document.getElementById(itemId).onclick = function() {sendValue(itemId);};
            };
        // console.log("Found inputID: " + inputId + " type: " + element.type);
        switch (element.type){
            case "number":
                element.value = removeUnits(element.dataset.cdc);
                if (inputId == "RPOSI") {
                    updateCameraBox(element.value);
                }
                break;
            case "text":
                element.value = element.dataset.cdc;
                break;
            case "url":
                element.value = element.dataset.cdc;
                break;
            default:
                console.log("Bad input type: " + element.type);
                break;
        }
    } else if (document.getElementById(selectId)) {
        var element = document.getElementById(selectId);
        element.onchange = (event) => { document.getElementById(itemId).disabled = false; 
            document.getElementById(itemId).onclick = function() {sendValue(itemId);};};

        switch (element.dataset.cdc) {
            case "Disabled":
            case "0":
                element.value = 0;
                break;
            case "Manual":
            case "1":
                element.value = 1;
                break;
            case "Off":
            case "2":
                element.value = 2;
                break;
            case "Boolean":
            case "3":
                element.value = 3;
                break;
            default:
                element.value = Number(element.dataset.cdc);
                //console.log("Bad Select value: <" + element.dataset.cdc + "> for " + itemId);
                break;
        }

    } else {
        console.log("No Input or Select found for: " + itemId);
        return;
    }
    

}

function blockInput() {
    allcButtons = [...document.getElementsByClassName("cbtn")];
    allcButtons.forEach( function(item){
        var itemId = item.id;
        var inputId = itemId + "I";
        var selectId = itemId + "S";

        if (document.getElementById(inputId)) {
            document.getElementById(inputId).disabled = true;
        } else if (document.getElementById(selectId)) {
            document.getElementById(selectId).disabled = true;
        }
    } );
    if (homeButtonPresent) {
        document.getElementById('RHOM').disabled = true;
    }
}

function restoreInput() {
    allcButtons = [...document.getElementsByClassName("cbtn")];
    allcButtons.forEach( function(item){
        var itemId = item.id;
        var inputId = itemId + "I";
        var selectId = itemId + "S";
        if (document.getElementById(itemId)) {
            if (!document.getElementById(itemId).classList.contains("hidden")) {
                if (document.getElementById(inputId)) {
                    document.getElementById(inputId).disabled = false;
                } else if (document.getElementById(selectId)) {
                    document.getElementById(selectId).disabled = false;
                }
            }
        }
    } );
    if (homeButtonPresent) {
        document.getElementById('RHOM').disabled = false;
    }
    if (document.getElementById("loader")) {
        document.getElementById("loader").style.display = "block";
    }
}

function initButtons() {
    allcButtons = [...document.getElementsByClassName("cbtn")];
    // console.log(allcButtons);
    allcButtons.forEach( function(element){setChangeItem(element);} );
    if (!(rotatorIsMoving || rotatorIsHoming)) {
        document.getElementById("loader").style.display = "none";
    } else {
        blockInput();
    }
    if (reloadSavedPositions) {
        loadSavedPositions();
    }
}

function logoutCDC() {
    var xhr = new XMLHttpRequest();
    xhr.open("GET", "/logout", true);
    xhr.send();
    setTimeout(function(){ window.open("/","_self"); }, 1000);
}