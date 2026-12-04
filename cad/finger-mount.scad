// Finger Mouse — parametric finger mount
// OpenSCAD. Print in PLA, 0.2mm layer, 20% infill, no supports.
// Measure your finger, change the numbers below, export STL.
//
// Authors: Huzaifa Adi et al. License: MIT.

// --- Change these to fit ---
finger_diameter = 18;   // mm, measure around the finger, / pi
finger_length   = 28;   // mm, length of the mount along the finger
wall            = 2.0;  // mm wall thickness
sensor_length   = 22;   // mm, MPU6050 board length
sensor_width    = 16;   // mm, MPU6050 board width
sensor_thick    = 3;    // mm, board + clearance

$fn = 64;

module finger_ring() {
  difference() {
    // outer cylinder, cut in half lengthwise so it clips on
    cylinder(h = finger_length, d = finger_diameter + wall*2);
    translate([0, 0, -1])
      cylinder(h = finger_length + 2, d = finger_diameter);
    // open the bottom 100 degrees so it clips on, not a closed ring
    translate([-50, -50, -1])
      cube([100, 50, finger_length + 2]);
  }
}

module sensor_tray() {
  // flat tray on top of the ring for the MPU6050
  translate([-sensor_width/2, 0, finger_diameter/2 + wall - 0.5])
    cube([sensor_width, sensor_length, sensor_thick]);
  // side walls to stop the board sliding
  translate([-sensor_width/2 - 1, 0, finger_diameter/2 + wall - 0.5])
    cube([1, sensor_length, sensor_thick + 2]);
  translate([sensor_width/2, 0, finger_diameter/2 + wall - 0.5])
    cube([1, sensor_length, sensor_thick + 2]);
}

// Ring lies along Y in the model; rotate for printing flat if needed.
finger_ring();
sensor_tray();

// Print tip: print with the ring opening facing down, add a brim
// if the first layer lifts. Test fit in PLA before printing in PETG.
