// ******************************************************************
// CheapoCAA filelist and file management page javascript functions
// Details at https://github.com/hcomet/CheapoCAA
// (c) Copyright Stephen Hillier 2026. All Rights Reserved.
// ******************************************************************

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