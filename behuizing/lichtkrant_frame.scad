// =====================================================================
//  Lichtkrant-omlijsting voor ESP32-C3 MQTT Lichtkrant Klein
//  12 x MAX7219 8x8 (3 x FC-16 4-in-1 module, 128 x 32 mm) naast elkaar
//  - modules klikken vast met veerhaakjes in de rand
//  - 2 status-LEDs (3 mm) rechtsonder, 1 LDR (GL5528, 5 mm) linksonder
//  - 2 achterplaten over de naden heen, met verzonken schroeven in het frame
//  - ophangen aan 2 schroeven (sleutelgaten) of van achter door een plank
//  Printen: voorkant op het bed, zwart PETG of PLA, 4 wanden.
//  Let op: "links/rechts" in de comments = gezien vanaf de VOORKANT.
// =====================================================================

/* [Layout] */
cols        = 12;    // matrixen naast elkaar (3 FC-16 modules = 12)
pitch       = 32;    // maat van 1 matrix (mm)
per_part    = 4;     // matrixen per printdeel (4 = 1 FC-16 module)

/* [Module - MEET JE EIGEN MODULE!] */
mod_h       = 12;    // voorkant LEDs t/m achterkant printplaat (zonder pinnen)
tol_l       = 1.5;   // speling in de lengte (totaal)
tol_h       = 0.6;   // speling in de hoogte (totaal)
wire_gap    = 13;    // ruimte tussen de printplaat en de achterplaat, voor draden
exit_w      = 18;    // kabelopening in de zijkanten: breedte
exit_h      = 8;     // kabelopening in de zijkanten: hoogte (vanaf de achterkant)

/* [Frame] */
border      = 9;     // breedte rand
lip         = 2.5;   // dikte voorplaat
overlap     = 0.8;   // rand valt zo ver over de matrix
bevel       = 1.2;   // schuine kant rond het venster
edge_chamf  = 1.5;   // afschuining buitenrand voorkant

/* [Klikhaakjes] */
hook_w      = 6;     // breedte veerlip
hook_t      = 1.2;   // dikte veerlip
hook_gap    = 1.5;   // vrije ruimte achter de veerlip
hook_slit   = 0.7;   // zaagsnede naast de veerlip
hook_barb   = 1.2;   // hoe ver het haakje over de printplaat valt
hook_play   = 0.15;  // speling tussen haakje en printplaat

/* [Status-LEDs en LDR] */
led_d       = 3.1;   // 3.1 = 3 mm LED, 5.1 = 5 mm LED
led_flange  = 4.0;   // 4.0 = 3 mm LED, 6.0 = 5 mm LED
led_stop    = 2.0;   // diepte van de kraag (hoe ver de LED uitsteekt)
led_x       = [26, 34];  // vanaf de rechter buitenkant (voorkant gezien)
ldr_d       = 5.3;   // gat voor de LDR-kop
ldr_window  = 4.4;   // opening aan de voorkant (LDR stopt hier tegen)
ldr_from_left = 28;  // vanaf de linker buitenkant
spot_y      = 4.5;   // hoogte in de onderrand

/* [Bevestiging] */
screw_pilot = 2.5;   // voorboorgat 3.0 mm schroef (4.0 voor M3 inserts)
screw_depth = 12;
clear_d     = 3.4;
plate_t     = 2.5;
head_d      = 6.4;   // verzonken schroefkop (3 mm schroef)
plate_hole  = [40, 20];  // kabelgat in elke achterplaat
hang_dist   = 300;   // afstand tussen de 2 ophangschroeven
hang_head   = 8.5;   // gat voor de kop van de ophangschroef (kop max 8 mm)
hang_slot   = 4.4;   // sleuf voor de steel (schroef 4 mm)
hang_len    = 8;     // zo ver zakt de lichtkrant op de schroef
hang_deep   = 5;     // ruimte voor de schroefkop achter de plaat
n_plates    = 2;     // achterplaten (naden verspringen t.o.v. het frame)
dowel_d     = 3.2;
dowel_depth = 8;

/* [Welk deel] */
part = "all";  // [all, part1, part2, part3, back1, back2, assembly, exploded]

$fn = 40;
eps = 0.01;

// ---------- afgeleide maten ----------
PL = cols * pitch + tol_l;
PH = pitch + tol_h;
OL = PL + 2*border;
OH = PH + 2*border;
D  = lip + mod_h + wire_gap;
nparts = ceil(cols / per_part);
ldr_x = OL - ldr_from_left;

function cut_x(i) = (i <= 0) ? 0 : (i >= nparts) ? OL : border + tol_l/2 + i*per_part*pitch;
function plate_x(i) = i * OL / n_plates;

// klikhaakjes op elke matrixnaad binnen een module (niet op de printdeel-naden)
hook_xs = [for (m = [0 : nparts-1], k = [1 : per_part-1])
              if (m*per_part + k < cols) border + tol_l/2 + (m*per_part + k)*pitch];

// schroefposities (x, y)
screws = concat(
    [for (i = [0 : nparts-1], x = [cut_x(i) + 18, cut_x(i+1) - 18], y = [border/2, OH - border/2]) [x, y]],
    [for (x = [border/2, OL - border/2], y = [OH/2 - 17, OH/2 + 17]) [x, y]]);

// ---------- hulpvormen ----------
module chamfer_box(l, h, d, c) {
    hull() {
        translate([c, c, 0]) cube([l-2*c, h-2*c, eps]);
        translate([0, 0, c]) cube([l, h, d-c]);
    }
}

// maten voor de onderrand; de bovenrand is gespiegeld
z_root  = lip + 1.5;
z_catch = lip + mod_h + hook_play;
z_tip   = z_catch + 0.4 + hook_barb * 1.6;

module hook_cut(x) {
    yi = border;   // binnenkant rand (pocketwand)
    translate([x - hook_w/2 - hook_slit, yi - hook_t - hook_gap, z_root])
        cube([hook_w + 2*hook_slit, hook_gap, D]);                       // ruimte achter de lip
    for (sx = [x - hook_w/2 - hook_slit, x + hook_w/2])
        translate([sx, yi - hook_t - hook_gap, z_root]) cube([hook_slit, hook_t + hook_gap + eps, D]); // zaagsneden
    translate([x - hook_w/2 - eps, yi - hook_t - eps, z_tip]) cube([hook_w + 2*eps, hook_t + 2*eps, D]); // boven de punt
}

module hook_barb_shape(x) {
    // haakje steekt de pocket in: vlakke vangkant naar voren, schuine invoerkant naar achteren
    translate([x - hook_w/2 + 0.3, 0, 0]) rotate([90, 0, 90]) linear_extrude(hook_w - 0.6)
        polygon([[border - eps, z_catch], [border + hook_barb, z_catch],
                 [border + hook_barb, z_catch + 0.4], [border - eps, z_tip]]);
}

module both_sides() { children(); translate([0, OH, 0]) mirror([0, 1, 0]) children(); }

module spot_channel(x) {   // gootje van LED/LDR naar de pocket
    translate([x - 1.5, spot_y, D - wire_gap]) cube([3, border - spot_y + eps, wire_gap + eps]);
}

// ---------- frame ----------
module frame_full() {
    union() {
        difference() {
            chamfer_box(OL, OH, D, edge_chamf);

            // venster met schuine kant
            WL = PL - 2*overlap;  WH = PH - 2*overlap;
            hull() {
                translate([(OL-WL)/2 - bevel, (OH-WH)/2 - bevel, -eps]) cube([WL + 2*bevel, WH + 2*bevel, eps]);
                translate([(OL-WL)/2, (OH-WH)/2, lip]) cube([WL, WH, eps]);
            }
            translate([(OL-WL)/2, (OH-WH)/2, lip-eps]) cube([WL, WH, 1]);

            // pocket voor modules + bedrading
            translate([border, border, lip]) cube([PL, PH, D]);

            // uitsparing kopse kanten (draden aan de uiteinden)
            for (x = [border - 6, border + PL - eps])
                translate([x, OH/2 - 11, lip + 1]) cube([6 + eps, 22, D]);
            // kabeldoorvoer aan de achterkant, beide uiteinden
            for (x = [-eps, OL - border - eps])
                translate([x, OH/2 - exit_w/2, D - exit_h]) cube([border + 2*eps, exit_w, exit_h + eps]);

            // veerlipjes
            for (x = hook_xs) both_sides() hook_cut(x);

            // schroefgaten vanaf de achterkant
            for (s = screws) translate([s[0], s[1], D - screw_depth]) cylinder(d = screw_pilot, h = screw_depth + eps);

            // deuvelgaten op de naden
            for (i = [1 : nparts-1], y = [border/2, OH - border/2])
                translate([cut_x(i) - dowel_depth, y, lip + (D - lip)/2])
                    rotate([0, 90, 0]) cylinder(d = dowel_d, h = 2*dowel_depth);

            // status-LEDs (rechtsonder): gat, kraag-stop, gootje
            for (x = led_x) {
                translate([x, spot_y, -eps]) cylinder(d = led_d, h = D + 1);
                translate([x, spot_y, led_stop]) cylinder(d = led_flange, h = D);
                translate([x, spot_y, -eps]) cylinder(d1 = led_d + 0.8, d2 = led_d, h = 0.4);
                spot_channel(x);
            }

            // LDR (linksonder): kleine opening voor, de kop zit erachter
            translate([ldr_x, spot_y, -eps]) cylinder(d = ldr_window, h = 1);
            translate([ldr_x, spot_y, -eps]) cylinder(d1 = ldr_window + 1, d2 = ldr_window, h = 0.5);
            translate([ldr_x, spot_y, 0.8]) cylinder(d = ldr_d, h = D);
            spot_channel(ldr_x);
        }
        for (x = hook_xs) both_sides() hook_barb_shape(x);
    }
}

module part_n(i) {
    intersection() {
        frame_full();
        translate([cut_x(i) - (i == 0 ? 1 : 0), -1, -1])
            cube([cut_x(i+1) - cut_x(i) + (i == 0 || i == nparts-1 ? 1 : 0), OH + 2, D + 2]);
    }
}

// ---------- achterplaat ----------
// Sluit het frame en verbindt de delen over de naden heen.
// z = 0 is de muurkant (op het printbed), y loopt hier van boven naar beneden.
hang_y = OH/2 - hang_len/2;            // steel van de ophangschroef als hij hangt
function hang_x(i) = OL/2 + (i == 0 ? -1 : 1) * hang_dist/2;

module hang_shape(d_head, d_slot, h) {
    translate([0, hang_len, 0]) cylinder(d = d_head, h = h);
    hull() for (y = [0, hang_len]) translate([0, y, 0]) cylinder(d = d_slot, h = h);
}

module back_plate(i) {
    x0 = plate_x(i); x1 = plate_x(i+1);
    difference() {
        union() {
            translate([x0, 0, 0]) cube([x1 - x0, OH, plate_t]);
            // kapje over het sleutelgat: houdt de schroefkop weg bij de draden
            translate([hang_x(i), hang_y, 0])
                hang_shape(hang_head + 3, hang_head + 3, plate_t + hang_deep + 1.2);
        }
        for (s = screws) if (s[0] > x0 && s[0] < x1) translate([s[0], OH - s[1], 0]) {
            translate([0, 0, -eps]) cylinder(d = clear_d, h = plate_t + 1);
            translate([0, 0, -eps]) cylinder(d1 = head_d, d2 = clear_d, h = (head_d - clear_d)/2);
        }
        // kabelgat
        translate([(x0 + x1)/2 - plate_hole[0]/2, OH/2 - plate_hole[1]/2, -eps])
            cube([plate_hole[0], plate_hole[1], plate_t + 1]);
        // sleutelgat: smal aan de muurkant, ruim erachter
        translate([hang_x(i), hang_y, 0]) {
            translate([0, 0, -eps]) hang_shape(hang_head, hang_slot, plate_t + 2*eps);
            translate([0, 0, plate_t]) hang_shape(hang_head, hang_head, hang_deep);
        }
    }
}

// ---------- output ----------
if (part == "all") {
    for (i = [0 : nparts-1]) translate([i * 6, 0, 0]) part_n(i);
} else if (part == "assembly") {
    color("#222") for (i = [0 : nparts-1]) part_n(i);
    color("#555") for (i = [0 : n_plates-1]) translate([0, OH, D + plate_t]) rotate([180, 0, 0]) back_plate(i);
}
else if (part == "exploded") {
    color("#333") for (i = [0 : nparts-1]) part_n(i);
    color("#888") for (i = [0 : n_plates-1]) translate([0, OH, D + plate_t + 45]) rotate([180, 0, 0]) back_plate(i);
}
else if (part == "part1") part_n(0);
else if (part == "part2") part_n(1);
else if (part == "part3") part_n(2);
else if (part == "back1") back_plate(0);
else if (part == "back2") back_plate(1);
