# CheapoCAA 3D Model Files

All CheapoCAA components may be printed in PLA except for the NEMA 17 Motor Mount and the Temperature Sensor (DS18B20) Bracket. Both of these components are in contact with the stepper motor and need to printed in a
heat-resistant material such as PETG or ABS.

The Motor Cover and the Inspection Cover are multipart objects to support 
multicolor printing. When imported into your slicer you may see an import request:

```text
    The object from file Motor-Cover-Branded-V8.3mf is too small, and may be in meters or inches.
    Do you want to scale to millimeters?
```

Answer *No*.

The import process may create multiple objects instead of one object with multiple parts. If this occurs and you wish to do a multicolor print you will 
need to **Assemble** the parts into a single object. If you do not want to do
a multicolor print then delete the CheapoCAA branding objects.

All components were printed with 0.20 mm layers, 0.4 mm nozzle,
 4 walls, 5 top/bottom shells and 35% Gyroid infill. All components should import into the slicer in the correct orientation for printing.

The Upper Housing has a bearing channel that must be smooth and slide well against the PTFE tubing used as a bearing. The **Top Surface Pattern**
should be set to *Concentric* for this component.

The Motor Cover may require supports for the vents and the holes for the
barrel jack, rocker switch and USB jack. Tree supports worked well for me.

The Main Rotator Pulley is the hardest to achieve a good print result. It needs to be printed with the bearing surface up to get the best finish for supporting
the PTFE tubing used as a bearing. In this orientation the bottom side requires support
over most of the surface. The Main Rotator Pulley is also a multipart component
with a small disc that can be printed in another color to help identify where the limit switch trigger is on the pulley. It may be removed for a single color
print.


|Component|Printer File|
|:------|---|
|Upper Housing|[Upper-housing-V8.3mf](./Upper-housing-V8.3mf)|
|Lower Housing|[Lower-housing-V6.3mf](./Lower-housing-V6.3mf)|
|Inspection Cover|[Lower-Housing-Inspection-Cover-V2.3mf](./Lower-Housing-Inspection-Cover-V2.3mf)|
|Motor Cover|[Motor-Cover-Branded-V8.3mf](./Motor-Cover-Branded-V8.3mf)|
|Main Rotator Pulley|[GT2-190-V7.3mf](./GT2-190-V7.3mf)|
|ESP32-S3 Expansion Board Bracket part 1|[ESP32S3-X-Board-holder-V2-a.3mf](./ESP32S3-X-Board-holder-V2-a.3mf)|
|ESP32-S3 Expansion Board Bracket part 1|[ESP32S3-X-Board-holder-V2-b.3mf](./ESP32S3-X-Board-holder-V2-b.3mf)|
|TMC2209 Bracket part 1|[TMC2209-Driver-Holder-V2-a.3mf](./TMC2209-Driver-Holder-V2-a.3mf)|
|TMC2209 Bracket part 2|[TMC2209-Driver-Holder-V2-b.3mf](./TMC2209-Driver-Holder-V2-b.3mf)|
|Limit Switch Bracket|[Limit-Switch-bracket-V4.3mf](./Limit-Switch-bracket-V4.3mf)|
|Limit Switch Wire Restraint|[Limit-Switch-Wire-Restraint-V1.3mf](./Limit-Switch-Wire-Restraint-V1.3mf)|
|Idler Pulley Brace|[Pulley-brace-V2.3mf](./Pulley-brace-V2.3mf)|
|NEMA 17 Motor Mount|[NEMA17-mount-V12.3mf](./NEMA17-mount-V12.3mf)|
|Temperature Sensor Bracket|[DS18B20-Bracket-V3.3mf](./DS18B20-Bracket-V3.3mf)|
|Nut Insert Helper|[Nut-insert-helper.3mf](./Nut-insert-helper.3mf)|
|Bearing Pry Bar|[Bearing-pry-bar.3mf](./Bearing-pry-bar.3mf)|

The *CheapoCAA-V1.step* file includes all 3D-printable components used in the
CheapoCAA rotator.  View the model on [ONLINE 3D VIEWER](https://3dviewer.net/#model=https://raw.githubusercontent.com/hcomet/CheapoCAA/refs/heads/main/3D-Models/CheapoCAA-V1.step).

Two 3D-printable helper parts are provided. The Nut Inset Helper can
be used to help insert the 45&deg; angled M3 nut into the Nema 17 motor mount. The Bearing Pry Bar can be used to help separate the Main Rotator Pulley and Upper Housing once they've been snapped together. 

