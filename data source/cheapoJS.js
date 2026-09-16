var modeCount = 0;
var outstandingQueries = 0;
var refreshCount = 0;
var rotatorIsMoving = false;
var rotatorIsHoming = false;
var rotatorInConfigureMode = false;
var reloadSavedPositions = false;
var blockReloadSavedPositions = true;
var savedPositionsExist = false;
var absolutePositionOffset = 0.0;

// MD5 function from https://github.com/simetrio/md5-js-tools
var MD5;(()=>{"use strict";var r={d:(n,t)=>{for(var e in t)r.o(t,e)&&!r.o(n,e)&&Object.defineProperty(n,e,{enumerable:!0,get:t[e]})},o:(r,n)=>Object.prototype.hasOwnProperty.call(r,n),r:r=>{"undefined"!=typeof Symbol&&Symbol.toStringTag&&Object.defineProperty(r,Symbol.toStringTag,{value:"Module"}),Object.defineProperty(r,"__esModule",{value:!0})}},n={};(()=>{r.r(n),r.d(n,{MD5:()=>d,generate:()=>e});var t=function(r){r=r.replace(/\r\n/g,"\n");for(var n="",t=0;t<r.length;t++){var e=r.charCodeAt(t);e<128?n+=String.fromCharCode(e):e>127&&e<2048?(n+=String.fromCharCode(e>>6|192),n+=String.fromCharCode(63&e|128)):(n+=String.fromCharCode(e>>12|224),n+=String.fromCharCode(e>>6&63|128),n+=String.fromCharCode(63&e|128))}return n};function e(r){var n,e,o,d,l,C,h,v,S,m;for(n=function(r){for(var n,t=r.length,e=t+8,o=16*((e-e%64)/64+1),u=Array(o-1),a=0,f=0;f<t;)a=f%4*8,u[n=(f-f%4)/4]=u[n]|r.charCodeAt(f)<<a,f++;return a=f%4*8,u[n=(f-f%4)/4]=u[n]|128<<a,u[o-2]=t<<3,u[o-1]=t>>>29,u}(t(r)),h=1732584193,v=4023233417,S=2562383102,m=271733878,e=0;e<n.length;e+=16)o=h,d=v,l=S,C=m,h=a(h,v,S,m,n[e+0],7,3614090360),m=a(m,h,v,S,n[e+1],12,3905402710),S=a(S,m,h,v,n[e+2],17,606105819),v=a(v,S,m,h,n[e+3],22,3250441966),h=a(h,v,S,m,n[e+4],7,4118548399),m=a(m,h,v,S,n[e+5],12,1200080426),S=a(S,m,h,v,n[e+6],17,2821735955),v=a(v,S,m,h,n[e+7],22,4249261313),h=a(h,v,S,m,n[e+8],7,1770035416),m=a(m,h,v,S,n[e+9],12,2336552879),S=a(S,m,h,v,n[e+10],17,4294925233),v=a(v,S,m,h,n[e+11],22,2304563134),h=a(h,v,S,m,n[e+12],7,1804603682),m=a(m,h,v,S,n[e+13],12,4254626195),S=a(S,m,h,v,n[e+14],17,2792965006),h=f(h,v=a(v,S,m,h,n[e+15],22,1236535329),S,m,n[e+1],5,4129170786),m=f(m,h,v,S,n[e+6],9,3225465664),S=f(S,m,h,v,n[e+11],14,643717713),v=f(v,S,m,h,n[e+0],20,3921069994),h=f(h,v,S,m,n[e+5],5,3593408605),m=f(m,h,v,S,n[e+10],9,38016083),S=f(S,m,h,v,n[e+15],14,3634488961),v=f(v,S,m,h,n[e+4],20,3889429448),h=f(h,v,S,m,n[e+9],5,568446438),m=f(m,h,v,S,n[e+14],9,3275163606),S=f(S,m,h,v,n[e+3],14,4107603335),v=f(v,S,m,h,n[e+8],20,1163531501),h=f(h,v,S,m,n[e+13],5,2850285829),m=f(m,h,v,S,n[e+2],9,4243563512),S=f(S,m,h,v,n[e+7],14,1735328473),h=i(h,v=f(v,S,m,h,n[e+12],20,2368359562),S,m,n[e+5],4,4294588738),m=i(m,h,v,S,n[e+8],11,2272392833),S=i(S,m,h,v,n[e+11],16,1839030562),v=i(v,S,m,h,n[e+14],23,4259657740),h=i(h,v,S,m,n[e+1],4,2763975236),m=i(m,h,v,S,n[e+4],11,1272893353),S=i(S,m,h,v,n[e+7],16,4139469664),v=i(v,S,m,h,n[e+10],23,3200236656),h=i(h,v,S,m,n[e+13],4,681279174),m=i(m,h,v,S,n[e+0],11,3936430074),S=i(S,m,h,v,n[e+3],16,3572445317),v=i(v,S,m,h,n[e+6],23,76029189),h=i(h,v,S,m,n[e+9],4,3654602809),m=i(m,h,v,S,n[e+12],11,3873151461),S=i(S,m,h,v,n[e+15],16,530742520),h=c(h,v=i(v,S,m,h,n[e+2],23,3299628645),S,m,n[e+0],6,4096336452),m=c(m,h,v,S,n[e+7],10,1126891415),S=c(S,m,h,v,n[e+14],15,2878612391),v=c(v,S,m,h,n[e+5],21,4237533241),h=c(h,v,S,m,n[e+12],6,1700485571),m=c(m,h,v,S,n[e+3],10,2399980690),S=c(S,m,h,v,n[e+10],15,4293915773),v=c(v,S,m,h,n[e+1],21,2240044497),h=c(h,v,S,m,n[e+8],6,1873313359),m=c(m,h,v,S,n[e+15],10,4264355552),S=c(S,m,h,v,n[e+6],15,2734768916),v=c(v,S,m,h,n[e+13],21,1309151649),h=c(h,v,S,m,n[e+4],6,4149444226),m=c(m,h,v,S,n[e+11],10,3174756917),S=c(S,m,h,v,n[e+2],15,718787259),v=c(v,S,m,h,n[e+9],21,3951481745),h=u(h,o),v=u(v,d),S=u(S,l),m=u(m,C);return g(h)+g(v)+g(S)+g(m)}function o(r,n){return r<<n|r>>>32-n}function u(r,n){var t,e,o,u,a;return o=2147483648&r,u=2147483648&n,a=(1073741823&r)+(1073741823&n),(t=1073741824&r)&(e=1073741824&n)?2147483648^a^o^u:t|e?1073741824&a?3221225472^a^o^u:1073741824^a^o^u:a^o^u}function a(r,n,t,e,a,f,i){return r=u(r,u(u(function(r,n,t){return r&n|~r&t}(n,t,e),a),i)),u(o(r,f),n)}function f(r,n,t,e,a,f,i){return r=u(r,u(u(function(r,n,t){return r&t|n&~t}(n,t,e),a),i)),u(o(r,f),n)}function i(r,n,t,e,a,f,i){return r=u(r,u(u(function(r,n,t){return r^n^t}(n,t,e),a),i)),u(o(r,f),n)}function c(r,n,t,e,a,f,i){return r=u(r,u(u(function(r,n,t){return n^(r|~t)}(n,t,e),a),i)),u(o(r,f),n)}function g(r){var n,t="",e="";for(n=0;n<=3;n++)t+=(e="0"+(r>>>8*n&255).toString(16)).substr(e.length-2,2);return t}var d={generate:e}})(),MD5=n})();

// ----------------------------------------------------------------------------
// Initialization
// ----------------------------------------------------------------------------

window.addEventListener('load', onLoad);

function onLoad(event) {
    var homingElement = document.getElementById("RHMGH");
    var movingElement = document.getElementById("RMVGH");
    var flipRotatorElement = document.getElementById("flipRotatorBox");  
    var savedPosElement = document.getElementById("SSVDPOSS");
    //var cameraBox = document.getElementById("cameraBox")
    if (document.getElementById("loader")) {
        document.getElementById("loader").style.display = "block";
        initButtons();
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
        if (document.getElementById("MTPP").dataset.cdc < 0) {
            // Hide the temperature gauge
            document.getElementById("tempGauge").style = "display: none;";
        } else {
            var motorTemp = removeUnits(document.getElementById("MTP").dataset.cdc);
            
            displayMotorTemp(motorTemp);
            setTimeout(updateMotorTemp(), 30000);
        }

        // if flip is present then must be on the Rotator Controls page
        // set warning for Rotator Mode if needed
        //if (document.getElementById("RTMDH").dataset.cdc != "1") {
        //    document.getElementById("modeWarning").style = "display: none;";
        //}
    }
    if (homingElement) {
        if (homingElement.dataset.cdc == "1") {
            document.getElementById("loader").style.display = "block";  
            rotatorIsHoming = true;
            setTimeout(checkIfRotatorHoming, 1500);
        }
    }  
    if (movingElement) {
        if (movingElement.dataset.cdc == "1") {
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
// File Upload handling
// ----------------------------------------------------------------------------
var fileListCount = 0;
var fileListItem = 0;
function uploadFile() {
  const fileList = document.getElementById("file2").files;
  fileListCount = fileList.length;
  //console.log("Files uploaded: " + fileListCount);
  postFileToServer( 0 );
}
function postFileToServer(fileIndex) {
  if (fileIndex <= (fileListCount-1)) {
    const fileList = document.getElementById("file2").files; 
    document.getElementById("filename").innerHTML =  fileList[fileIndex].name + ": ";
    var formdata = new FormData();
    //console.log("File" + fileIndex + ": " + fileList[fileIndex].name);
    formdata.append("file2", fileList[fileIndex]);
    var ajax = new XMLHttpRequest();
    ajax.upload.addEventListener("progress", fProgressHandler, false);
    ajax.addEventListener("load", completeHandler, false);
    ajax.open("POST", "/upload");
    ajax.send(formdata);
  } else {
    alert("Incorrect file index " + fileIndex + " versus max index " + (fileListCount - 1));
  }
}
function fProgressHandler(event) {
  document.getElementById("filesize").innerHTML =  event.loaded + " bytes";
  var percent = (event.loaded / event.total) * 100;
  document.getElementById("status").innerHTML = "Completed: " + Math.round(percent) + "&percnt;";
  if (percent >= 100) {
    document.getElementById("status").innerHTML = (fileListItem+1) + " of " + fileListCount + " files completed: 100%";
  }
}
function completeHandler(event) {
  if (fileListItem < (fileListCount - 1) ) {
    fileListItem += 1;
    document.getElementById("status").innerHTML = "Files Uploaded: " + (fileListItem + 1) + " of " + fileListCount;
    postFileToServer(fileListItem);
  } else {
    document.getElementById("status").innerHTML = "Upload Complete";
    xmlhttp = new XMLHttpRequest();
    xmlhttp.onreadystatechange = function() {
      if (this.readyState == 4 && this.status == 200) {
          document.getElementById("filelist").innerHTML = xmlhttp.responseText;
      }
    };
    xmlhttp.open("GET", "/filelist", true);
    xmlhttp.send();
    document.getElementById("status").innerHTML = "Upload of all (" + (fileListItem + 1) + ") files successful.";
    document.getElementById("file2").outerHTML = "<input type=\"file\" name=\"file2\" id=\"file2\" multiple/>";
    document.getElementById('iupload').disabled = true;
    document.getElementById('file2').addEventListener('change', function() {document.getElementById('iupload').disabled = false;  });
    fileListCount = 0;
    fileListItem = 0;
  }
}

function deleteFile(filename) {
    if (confirm("Confirm file delete for: " + filename)) {
        xmlhttp = new XMLHttpRequest();
        xmlhttp.onreadystatechange = function() {
            if (this.readyState == 4 && this.status == 200) {
                document.getElementById("filelist").innerHTML = xmlhttp.responseText;
            }
        };
        xmlhttp.open("GET", "/delete?file=" + filename, true);
        xmlhttp.send();
    }
}

// ----------------------------------------------------------------------------
// Button handling
// ----------------------------------------------------------------------------

// Send HTTP request to set the value for the item
function setValue( item ) {
    var itemId = item.id;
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
            var value = Object.values(jsonResponse)[0];

            if (document.getElementById(inputId)) {
                if (document.getElementById(inputId).type == "number") {
                    document.getElementById(inputId).dataset.cdc = value;
                }
                else
                    document.getElementById(inputId).dataset.cdc = convertHTML(value);
            } else if (document.getElementById(selectId)) {
                document.getElementById(selectId).dataset.cdc = value;
            } else {
                console.log("No Input or Select found for: " + itemId);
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

// refresh the data for all inputs with cbtn class buttons
function refreshData() {
    //console.log("***Refresh Data***");
    allcButtons = [...document.getElementsByClassName("cbtn")];
    // console.log(allcButtons);
    allcButtons.forEach( function(element){setValue(element);} );
}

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
        var wrapPosition = document.getElementById("RWPS").value;
        var absolutePosition = removeUnits(document.getElementById("RABPI").dataset.cdc);
        var rotatorPosDegrees = removeUnits(document.getElementById("RPOSI").dataset.cdc);
        var homePointerDegrees = rotatorPosDegrees - absolutePosition;
        var wrapPointerDegrees = 0;
        var activeZoneDegrees = removeUnits(document.getElementById("RACZH").dataset.cdc);
        var wrapZonePath = document.getElementById("wrapZone");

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
        //console.log("Rotate homePointer: " + homePointerDegrees);
        //console.log("Rotate wrapPointer: " + wrapPointerDegrees);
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
            console.log( txId + " JSON Response: ", jsonResponse);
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

function checkIfRotatorMoving() {
    var isMovingCmd = "RMVG";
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
            if (itemId == isMovingCmd) {
                var value = Object.values(jsonResponse)[0];
                if (value == "1") {
                    rotatorIsMoving = true;
                    setTimeout(updateRotatorPosition, 1500);
                } else {
                    rotatorIsMoving = false;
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
                    document.getElementById('RHOM').disabled = false;
                    reloadSavedPositions = savedPositionsExist;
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
            setTimeout(updateRotatorPosition, 1500);
            rotatorIsMoving = true;
        }
    }
    if (itemId == "RRST") {
        let newSteps = parseInt(value);
        if (newSteps >= 0) {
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
            case "Automatic":
            case "Weather Query": 
            case "Dew Point":
            case "Open-Meteo":
            case "Disabled":
            case "0":
                element.value = 0;
                break;
            case "Manual":
            case "External Input":
            case "Temperature":
            case "OpenWeather":
            case "Controller":
            case "1":
                element.value = 1;
                break;
            case "Off":
            case "Midpoint":
            case "External Source":
            case "PWM":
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

function initButtons() {
    allcButtons = [...document.getElementsByClassName("cbtn")];
// console.log(allcButtons);
    allcButtons.forEach( function(element){setChangeItem(element);} );
    if (!(rotatorIsMoving || rotatorIsHoming)) {
        document.getElementById("loader").style.display = "none";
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

function httpOTAAvailability( value) {
    if (value == "NOSUPPORT") {
        document.getElementById("fwUpdateNotAvailable").style.display = "block";
        document.getElementById("fwUpdateNotAvailable").innerHTML = "Not supported.";
        document.getElementById("fwUpdateAvailable").style.display = "none";
        document.getElementById("readfota").style.display = "none";
    } else {
        if (value != "NOFWUPDATE") {
            document.getElementById("fwUpdateAvailable").style.display = "block";
            document.getElementById("fwUpdateNotAvailable").style.display = "none";
        } else {
            document.getElementById("fwUpdateNotAvailable").style.display = "block";
            document.getElementById("fwUpdateNotAvailable").innerHTML = "No update available. Currently at latest version.";
            document.getElementById("fwUpdateAvailable").style.display = "none";
        }
    }
}
function updateOTAError(message) {
    var errorElement = document.getElementById("otaerror");
    console.log("OTA update error: " + message);
    if (message=="") {
        document.getElementById("otaerror").style.display = "hidden";
    } else {
        document.getElementById("otaerror").style.display = "block";
    }
    document.getElementById("otaerror").innerHTML = message;
 }

function httpOTAUpload() {
    var password = MD5.generate("admin:CheapoCAA:" + document.getElementById("HTTPOTAPWD").value);
    var xhr = new XMLHttpRequest();
    var source = new EventSource('/events');
    //console.log("Set up HTTP OTA");
    if (!!window.EventSource) {
       source.addEventListener('open', (e) => {document.getElementById("status").innerHTML = "HTTP OTA Connected.";});
       source.addEventListener('status', (e) => {document.getElementById("filename").innerHTML = e.data;});
       source.addEventListener('error', (e) => {if (e.target.readyState != EventSource.OPEN) {updateOTAError("Events Disconnected");}else{updateOTAError(e.data);}});
       source.addEventListener('message', (e) => {document.getElementById("status").innerHTML = e.data;});
       source.addEventListener('progress', (e) => {httpOTAProgress(e.data);});
       source.addEventListener('reboot', (e) => {otaReboot(e.data);});
    } else {
       console.log("something is broken");
    }
    xhr.open("POST", "/updatehtml", true);
    xhr.setRequestHeader("Content-Type", "application/x-www-form-urlencoded");
    xhr.send("password=" + encodeForHTTP(password));
    //console.log("Sent OTA request");
 }
 function httpOTAProgress( value ) {
    
    if (value > 0) {
        document.getElementById("filesize").innerHTML = " " + value + "&percnt; ";
    } else {
        document.getElementById("filesize").innerHTML = " ";
    }

 }
 function otaReboot( message ) {
    if (message == "Refresh") {
        setTimeout(function () { location.reload(); }, 5000);
    }
 }
 function fileOTAUpload() {
    var file = document.getElementById("file1").files[0];
    document.getElementById("filename").innerHTML = document.getElementById("file1").value.replace(/.*[\/\\]/, '') + ": ";
    var formdata = new FormData();
    formdata.append("method", "file");
    formdata.append("file1", file);
    var ajax = new XMLHttpRequest();
    ajax.upload.addEventListener("progress", progressHandler, false);
    ajax.open("POST", "/update");
    ajax.send(formdata);
 }

 function progressHandler(event) {
    document.getElementById("filesize").innerHTML = event.loaded + " bytes";
    var percent = (event.loaded / event.total) * 100;
    document.getElementById("status").innerHTML = "Completed: " + Math.round(percent) + "&percnt;";
    if (percent >= 100) {
       document.getElementById("status").innerHTML = "Completed: 100&percnt; Wait for Reload.";
       document.getElementById("iupload").disabled = true;
       setTimeout(function () { location.reload(); }, 5000);
    }
 }

 function rebootDevice() {
    if (confirm("Confirm Reboot")) {
       xmlhttp = new XMLHttpRequest();
       xmlhttp.open("GET", "/reboot", true);
       xmlhttp.send();
    }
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
    if (confirm("Confirm STOP movement")) {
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
        xhr.send("RABM=NOW");
    }
 }

 function checkPasswordUpdate() {
    if ((document.getElementById("newpassword").value != "") &&
       (document.getElementById("newpassword").value == document.getElementById("confpassword").value) &&
       (document.getElementById("oldpassword").value != "")) {
       document.getElementById('passwordButton').disabled = false;
    } else {
       document.getElementById('passwordButton').disabled = true;
    }
 }

 function changePassword() {
    // MD5(user:realm:pass)
    var newPassword = MD5.generate("admin:CheapoCAA:" + document.getElementById("newpassword").value);
    var oldPassword = MD5.generate("admin:CheapoCAA:" + document.getElementById("oldpassword").value);
    var confPassword = MD5.generate("admin:CheapoCAA:" + document.getElementById("confpassword").value);
    if (newPassword != confPassword) {
       alert("New Passwords do not match");
       document.getElementById('passwordButton').disabled = true;
       return;
    }
    var xhr = new XMLHttpRequest();
    document.getElementById("loader").style.display = "block";
    xhr.open("POST", "/setpassword", true);
    xhr.setRequestHeader("Content-Type", "application/x-www-form-urlencoded");
    xhr.send("newpassword=" + encodeForHTTP(newPassword) + "&oldpassword=" + encodeForHTTP(oldPassword));
    setTimeout(function () { location.reload(); }, 1000);
 }
var wifiJson = {};
var wifiInfo = [];
async function loadWifi() {

    var response;
    var wifiSelect = document.getElementById("wifiName");
    var wifiSSID = document.getElementById("wifiSSID");
    var wifiPassword = document.getElementById("wifiPassword");
    var option;

    document.getElementById("wifiButton").disabled = true;
    document.getElementById("wifiPwdCheck").checked = false;
    document.getElementById("wifiPassword").type = "password";
    document.getElementById("loader").style.display = "block";
    try {
      response = await fetch(`CCAAWiFi.json`);
      if (!response.ok) {
         wifiJson = {};
         wifiInfo = [];
         throw new Error(`Response status: ${response.status}`);
      } else {
         wifiJson = await response.json();
         if (typeof wifiJson.wifi === 'undefined') {
            wifiInfo = [];
         } else {
            // console.log("wifiJson.wifi.length: ", wifiJson.wifi.length);
            if (typeof wifiJson.wifi.length === 'undefined') {
              wifiInfo = [];
            } else {
                wifiInfo = wifiJson.wifi;
            }
         }
      }
    } catch (error) {
      console.error(error.message);
    }
    // If json file blank or incomplete setup the defaults for some items
    if (typeof wifiJson.hostname === 'undefined') {
        wifiJson.hostname = "CheapoCAA";
    }
    if (wifiJson.hostname != document.getElementById("hostname").dataset.cdc) {
        document.getElementById("wifiMessage").innerHTML = 
        "<strong>Important:</strong> Hostname change to " + wifiJson.hostname + " requires reboot to take effect.";
    }
    if (typeof wifiJson.connectAttempts === 'undefined') {
        wifiJson.connectAttempts = "15";
    }
    if (typeof wifiJson.tryAPs === 'undefined') {
        wifiJson.tryAPs = "1";
    }
    // console.log(response);
    // console.log(wifiJson);
    // console.log(wifiInfo);
    for (var i = wifiSelect.options.length-1; i >= 0; i--) {
      wifiSelect.remove(i);
    }
    for (var i = 0; i < wifiInfo.length; i++) {
        option = document.createElement("option");
        option.text = wifiInfo[i].ssid;
        option.value = i;
        wifiSelect.add(option, wifiSelect[i]);
    }
    
    option = document.createElement("option");
    option.text = "Add Wifi";
    option.value = wifiInfo.length;
    wifiSelect.add(option, wifiSelect[wifiInfo.length]);
    if (wifiInfo.length == 0) {
      wifiSSID.value = "";
      wifiSSID.placeholder = "Enter SSID";
      wifiPassword.value = "";
      wifiPassword.placeholder = "Enter Password";
    } else {
        wifiSSID.value = wifiInfo[0].ssid;  
        wifiPassword.value = wifiInfo[0].password;
    }
    document.getElementById("loader").style.display = "none";

}

function wifiSelectChange() {
    var wifiSelect = document.getElementById("wifiName");
    var wifiSSID = document.getElementById("wifiSSID");
    var wifiPassword = document.getElementById("wifiPassword");
    var index = wifiSelect.value;

    document.getElementById("wifiPassword").type = "password";
    document.getElementById("wifiPwdCheck").checked = false;
    if (index == wifiInfo.length) {
        wifiSSID.value = "";
        wifiSSID.placeholder = "Enter SSID";
        wifiPassword.value = "";
        wifiPassword.placeholder = "Enter Password";
        return;
    }
    wifiSSID.value = wifiInfo[index].ssid;
    wifiPassword.value = wifiInfo[index].password;
}
 
function updateWifi() {
    let newWifiJson = {...wifiJson};
    var wifiSelect = document.getElementById("wifiName");
    var wifiSSID = document.getElementById("wifiSSID");
    var wifiPassword = document.getElementById("wifiPassword");
    var index = wifiSelect.value;
    document.getElementById("loader").style.display = "block";
    document.getElementById("wifiMessage").innerHTML = "<strong>Important:</strong> WiFi changes require reboot to take effect.";
    // console.log("Update Wifi: wifiInfo.length: " + wifiInfo.length + " Index: " + index + " SSID: " + wifiSSID.value + " Password: " + wifiPassword.value);
    if (index == wifiInfo.length) {
        var newWifi = {};
        newWifi.ssid = wifiSSID.value;
        newWifi.password = wifiPassword.value;
        wifiInfo.push(newWifi);
    } else {
        wifiInfo[index].ssid = wifiSSID.value;
        wifiInfo[index].password = wifiPassword.value;
    }
    var newWifiInfo = [];

    for (var i = 0; i < wifiInfo.length; i++) {
        if (wifiInfo[i].ssid == "") {
            continue;
        }
        newWifiInfo.push(wifiInfo[i]);
    }
    newWifiJson.wifi = newWifiInfo;

    var xhr = new XMLHttpRequest();
    document.getElementById("loader").style.display = "block";
    xhr.open("POST", "/setwifi", true);
    xhr.setRequestHeader("Content-Type", "application/x-www-form-urlencoded");
    xhr.onreadystatechange = function() {
        if (xhr.readyState == 4 && xhr.status == 200) {
            //console.log("Call loadWifi");
            loadWifi();
        }
    };
    xhr.send("wifi=" + encodeForHTTP(JSON.stringify(newWifiJson)));
}
function showWifiPassword() {
  var x = document.getElementById("wifiPassword");
  var wifiSelect = document.getElementById("wifiName");
  if (wifiSelect.value == wifiSelect.options.length-1) {
    if (x.type === "password") {
      x.type = "text";
    } else {
      x.type = "password";
    }
  } else {
   document.getElementById("wifiPwdCheck").checked = false;
  }
}
function updateHostname() {
    var previousHostname = document.getElementById("hostname").dataset.cdc;
    var newHostname = document.getElementById("hostname").value;
    let newWifiJson = {...wifiJson};

    newWifiJson.hostname = newHostname;
    document.getElementById("hostname").value = previousHostname;
    document.getElementById("hnButton").disabled = true;
    if (newHostname != previousHostname) {
        document.getElementById("wifiMessage").innerHTML = 
        "<strong>Important:</strong> Hostname change to " + newHostname + " requires reboot to take effect.";
    } else {
        document.getElementById("wifiMessage").innerHTML = "";
    }
    var xhr = new XMLHttpRequest();
    document.getElementById("loader").style.display = "block";
    xhr.open("POST", "/setwifi", true);
    xhr.setRequestHeader("Content-Type", "application/x-www-form-urlencoded");
    xhr.onreadystatechange = function() {
        if (xhr.readyState == 4 && xhr.status == 200) {
            //console.log("Call loadWifi");
            loadWifi();
        }
    };
    xhr.send("wifi=" + encodeForHTTP(JSON.stringify(newWifiJson)));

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
   
    console.log(response);
    console.log(savedPosJson);
    console.log(savedPosInfo);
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

    document.getElementById("loader").style.display = "none";

}
function addSavedPosition() {
    var savedPosName = document.getElementById("ASVDPOSI").value;
    var currentRABP = document.getElementById("RABPI").dataset.cdc;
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
    newSavedPos.RR = currentRR;
    newSavedPos.RHMT = currentRHMT;
    newSavedPos.RHMD = currentRHMD;

    if (currentRHMT != "1") {
        newSavedPos.RHOS = 0;
    } else {
        newSavedPos.RHOS = currentRHOS;
    }

    savedPosJson.SAVED.push(newSavedPos);

    console.log("New added Saved Pos: " + savedPosJson);
    document.getElementById("loader").style.display = "block";
    var xhr = new XMLHttpRequest();
    xhr.open("POST", "/setsavedpos", true);
    xhr.setRequestHeader("Content-Type", "application/x-www-form-urlencoded");
    xhr.onreadystatechange = function() {
        if (xhr.readyState == 4 && xhr.status == 200) {
            //console.log("Call loadWifi");
            loadSavedPositions();
        }
    };
    xhr.send("savedpos=" + encodeForHTTP(JSON.stringify(savedPosJson)));
}
function doSavedGoTo() {
    var savedPosGoTo = document.getElementById("SSVDPOSS");
    var index = savedPosGoTo.value;
    var rotatorOneDegreeInSteps = Number(document.getElementById("RSTR").dataset.cdc/360.0);
    var currentRHOS = document.getElementById("RHOSI").dataset.cdc;

    document.getElementById("SSVDPOSX").disabled = true;

    if (index == 0) {
        document.getElementById("SSVDPOSX").disabled = true;
        return;
    }
    console.log("1 degree: " + rotatorOneDegreeInSteps + " steps, current RHOS: " + currentRHOS + " saved RHOS: " + savedPosInfo[index-1].RHOS);
    if (Math.abs(savedPosInfo[index-1].RHOS - currentRHOS) > rotatorOneDegreeInSteps) {
        if (!confirm("Current rotator home offset," + currentRHOS + 
                " steps, is more than 1 degree different from the saved position home offset," + 
                savedPosInfo[index-1].RHOS + " steps.\n\nDo you want to continue?")) {
            return;
        }
    }

    document.getElementById("loader").style.display = "block";

    document.getElementById("RABPI").value = savedPosInfo[index-1].RABP;

    blockReloadSavedPositions = true;
    reloadSavedPositions = false;
    sendValue("RABP");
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
    console.log("Deleted Saved Pos: " + savedPosJson);
    var xhr = new XMLHttpRequest();
    xhr.open("POST", "/setsavedpos", true);
    xhr.setRequestHeader("Content-Type", "application/x-www-form-urlencoded");
    xhr.onreadystatechange = function() {
        if (xhr.readyState == 4 && xhr.status == 200) {
            //console.log("Call loadWifi");
            loadSavedPositions();
        }
    };
    xhr.send("savedpos=" + encodeForHTTP(JSON.stringify(savedPosJson)));
}