// =====================================================================
//  Kastje voor de eerdere P2000ESP-print (100 x 72 mm)
//  - print op 4 afstandsbusjes, 5 mm boven de bodem
//  - deksel: 2 lippen aan de USB-kant, 2 schroeven aan de kabelkant
//  - 4 oren om het kastje op te schroeven
//  - stofarm: plexiglas in het venster, dopje voor USB, schuifjes bij de stekkertjes
//  Printen: bodem, deksel en stopjes plat op het bed, zonder support.
//  Oorsprong: hoek linksonder van de print, van boven gezien (USB = +y).
// =====================================================================

/* [Uitvoering] */
esp        = "oled";   // [oled:ESP32-C3 met OLED direct op de print, supermini:SuperMini met antenne op het verloopprintje]
sm         = esp == "supermini";

/* [Print] */
pcb        = [100, 72, 1.6];
pcb_r      = 2.5;      // hoekradius (alleen voor het voorbeeld)
hole_in    = 4;        // schroefgat tot de rand van de print
standoff   = 5;        // hoogte tussen de bodem en de print
comp_h     = sm ? 35 : 26;   // vrije hoogte boven de print (met stekkertjes)

/* [Kast] */
wall       = 2.4;
floor_t    = 3;
lid_t      = 2.5;
gap        = 1;        // speling links en rechts van de print
gap_usb    = 2;        // speling aan de USB-kant (de USB steekt iets uit)
cable_zone = 17;       // ruimte voor draden en tie-wraps onder de print
corner_r   = 3;

/* [Schroeven] */
pilot      = 2.5;      // 3 mm schroef in plastic
standoff_d = 7;
post       = 8;        // schroefpaal voor het deksel
clear_d    = 3.4;
head_d     = 6.4;      // verzonken kop in het deksel
ear_hole   = 4.5;      // schroefgat in de oren

/* [Openingen] */
// SuperMini: pinrij 8,57 en 23,81 mm van de rand, dus de USB zit 3,8 mm naar links
usb_x      = sm ? 16.2 : 20;     // midden van de USB-poort
usb_z      = sm ? 26.3 : 13.7;   // midden van de USB-poort boven de print
slot_z     = sm ? 20 : 15;       // onderkant van de sleuven voor stekkertjes, boven de print
ant_d      = 6.5;                // gat voor de SMA-antennebus (alleen SuperMini)
ant_pos    = [36, 25];           // linkerkant: [y, hoogte boven de print]
usb_size   = [15, 10];
oled       = [20, 58.5];   // midden van het schermpje
oled_size  = [20, 15];
top_slots  = [[42, 12], [67, 26]];   // MAX7219 / leds en LDR: [midden, breedte]
wire_gap   = 1.8;                    // spleet onder de schuifjes, voor de draadjes
low_holes  = [[14, 8.5, 4.5], [24, 5.4, 3], [30, 5.4, 3], [36, 5.4, 3]];   // voeding IN / 3x MAX: [midden, breedte, hoogte]
tie_bars   = [14, 30];
relay_ys   = [30.92, 36, 41.08];   // NO, COM, NC
relay_size = [4, 7];   // opening per draad

/* [Deksel] */
pane       = [24, 19, 2];   // plaatje helder plexiglas (1 of 2 mm dik)
lip_h      = 4;
lip_t      = 1.6;
play       = 0.3;
tongue_x   = [3, 90];
tongue_w   = 6;

/* [Welk deel] */
part = "all";  // [all, bodem, deksel, stopjes, assembly, exploded]

$fn = 48;
eps = 0.01;

// ---------- afgeleide maten ----------
x0 = -gap;            x1 = pcb[0] + gap;
y0 = -cable_zone;     y1 = pcb[1] + gap_usb;
z_pcb = floor_t + standoff;          // onderkant print
z_top = z_pcb + pcb[2];              // bovenkant print
H = z_top + comp_h;                  // bovenrand van de bak
posts = [[x0 + post/2, y0 + post/2], [x1 - post/2, y0 + post/2]];
holes = [for (x = [hole_in, pcb[0]-hole_in], y = [hole_in, pcb[1]-hole_in]) [x, y]];

module rbox(ax, ay, bx, by, h, r) {
    hull() for (x = [ax + r, bx - r], y = [ay + r, by - r]) translate([x, y, 0]) cylinder(r = r, h = h);
}

module ear(y, s) {   // s = -1 links, 1 rechts
    xw = s < 0 ? x0 - wall : x1 + wall;
    difference() {
        hull() {
            translate([xw + s*8, y, 0]) cylinder(d = 13, h = floor_t);
            translate([xw - s*1, y, 0]) translate([-0.5, -9, 0]) cube([1, 18, floor_t]);
        }
        translate([xw + s*8, y, -eps]) cylinder(d = ear_hole, h = floor_t + 1);
    }
}

module tie_bar(x) {  // boogje op de bodem voor een tie-wrap (max 4 mm breed)
    // de draad ligt erop in de y-richting, de tie-wrap gaat er in de x-richting onderdoor
    translate([x - 4, -12.5, floor_t - eps]) difference() {
        cube([8, 9, 4.5]);
        translate([-1, 2, 0]) cube([10, 5, 2.5]);
    }
}

// ---------- bak ----------
module bodem() {
    difference() {
        union() {
            difference() {
                rbox(x0 - wall, y0 - wall, x1 + wall, y1 + wall, H, corner_r);
                translate([0, 0, floor_t]) rbox(x0, y0, x1, y1, H, 0.6);
            }
            for (p = posts) translate([p[0] - post/2 - eps, p[1] - post/2 - eps, 0])
                cube([post + 2*eps, post + 2*eps, H]);
            for (h = holes) translate([h[0], h[1], 0]) cylinder(d = standoff_d, h = z_pcb);
            for (x = tie_bars) tie_bar(x);
            for (y = [y0 + 12, y1 - 12], s = [-1, 1]) ear(y, s);
        }
        for (h = holes) translate([h[0], h[1], 1]) cylinder(d = pilot, h = z_pcb);
        for (p = posts) translate([p[0], p[1], H - 13]) cylinder(d = pilot, h = 14);

        // USB
        translate([usb_x - usb_size[0]/2, y1 - eps, z_top + usb_z - usb_size[1]/2])
            cube([usb_size[0], wall + 1, usb_size[1]]);
        // stekkertjes MAX7219, leds, LDR: open aan de bovenkant
        for (c = top_slots) translate([c[0] - c[1]/2, y1 - eps, z_top + slot_z]) cube([c[1], wall + 1, H]);
        // voeding en 5V naar de modules: laag, vlak voor de tie-wraps
        for (c = low_holes) translate([c[0] - c[1]/2, y0 - wall - 1, floor_t + 2]) cube([c[1], wall + 1 + eps, c[2]]);
        // schroefklem relais
        for (y = relay_ys) translate([x1 - eps, y - relay_size[0]/2, z_top + 1]) cube([wall + 1, relay_size[0], relay_size[1]]);
        // antenne
        if (sm) translate([x0 - wall - 1, ant_pos[0], z_top + ant_pos[1]]) rotate([0, 90, 0]) cylinder(d = ant_d, h = wall + 1 + eps);
        // sleuven voor de lippen van het deksel, dicht aan de buitenkant
        for (x = tongue_x) translate([x - tongue_w/2 - 0.5, y1 - eps, H - lip_h - 0.3])
            cube([tongue_w + 1, 1.7 + eps, 2.4]);
    }
}

// ---------- deksel (getekend zoals hij op de bak ligt, z = 0 is de bovenrand van de bak) ----------
module deksel() {
    difference() {
        union() {
            rbox(x0 - wall, y0 - wall, x1 + wall, y1 + wall, lid_t, corner_r);
            difference() {
                translate([0, 0, -lip_h]) rbox(x0 + play, y0 + play, x1 - play, y1 - play, lip_h + eps, 0.6);
                translate([0, 0, -lip_h - 1]) rbox(x0 + play + lip_t, y0 + play + lip_t, x1 - play - lip_t, y1 - play - lip_t, lip_h + 1, 0.6);
                for (p = posts) translate([p[0] - post/2 - 1, p[1] - post/2 - 1, -lip_h - 1])
                    cube([post + 1 + play, post + 1 + play, lip_h + 1]);
                // rechterpaal: speling aan de andere kant
                translate([posts[1][0] - post/2 - play, posts[1][1] - post/2 - 1, -lip_h - 1])
                    cube([post + 2, post + 1 + play, lip_h + 1]);
            }
            // rand waar het plexiglas in ligt (vastlijmen aan de binnenkant)
            if (!sm) translate([oled[0], oled[1], 0]) difference() {
                translate([-pane[0]/2 - 1.8, -pane[1]/2 - 1.8, -pane[2] - 0.2]) cube([pane[0] + 3.6, pane[1] + 3.6, pane[2] + 0.2 + eps]);
                translate([-pane[0]/2 - 0.2, -pane[1]/2 - 0.2, -pane[2] - 1]) cube([pane[0] + 0.4, pane[1] + 0.4, pane[2] + 1]);
            }
            // lippen, met schuine kant zodat ze zonder support printen
            for (x = tongue_x) translate([x - tongue_w/2, y1 - play - eps, -lip_h])
                rotate([90, 0, 90]) linear_extrude(tongue_w)
                    polygon([[0, 0], [1.8, 0], [1.8, 0.3], [0, 1.9]]);
        }
        for (p = posts) translate([p[0], p[1], 0]) {
            translate([0, 0, -eps]) cylinder(d = clear_d, h = lid_t + 1);
            translate([0, 0, lid_t - (head_d - clear_d)/2]) cylinder(d1 = clear_d, d2 = head_d, h = (head_d - clear_d)/2 + eps);
        }
        // venster boven het schermpje
        if (!sm) hull() {
            translate([oled[0] - oled_size[0]/2, oled[1] - oled_size[1]/2, -eps]) cube([oled_size[0], oled_size[1], eps]);
            translate([oled[0] - oled_size[0]/2 - 1.5, oled[1] - oled_size[1]/2 - 1.5, lid_t]) cube([oled_size[0] + 3, oled_size[1] + 3, eps]);
        }
    }
}

// ---------- stopjes ----------
// schuifje in een sleuf, gezien op zijn plek: valt van boven over de wand, het deksel houdt hem vast
module schuifje(c) {
    z0 = z_top + slot_z + wire_gap;
    h = H - 0.2 - z0;
    translate([c[0], y1, z0]) {
        translate([-c[1]/2 + 0.2, -0.2, 0]) cube([c[1] - 0.4, wall + 0.4, h]);
        translate([-c[1]/2 - 2, wall + 0.15, 0]) cube([c[1] + 4, 1.2, h]);
        translate([-c[1]/2 - 2, -1.35, 0]) cube([c[1] + 4, 1.2, h - lip_h - 0.5]);
    }
}

module usb_dop() {   // flens op het bed; de ribbels klemmen
    w = usb_size[0]; d = usb_size[1];
    translate([-w/2 - 2, -d/2 - 1.7, 0]) cube([w + 4, d + 3.4, 1.4]);
    translate([0, 0, 1.4 - eps]) difference() {
        union() {
            translate([-w/2 + 0.15, -d/2 + 0.15, 0]) cube([w - 0.3, d - 0.3, 2.2]);
            for (x = [-w/4, w/4], y = [-1, 1]) translate([x, y*(d/2 - 0.15), 0]) cylinder(r = 0.25, h = 2.2);
        }
        translate([-w/2 + 1.6, -d/2 + 1.6, 0]) cube([w - 3.2, d - 3.2, 3]);
    }
}

module stopjes_op_plek() {
    for (c = top_slots) schuifje(c);
    translate([usb_x, y1 + wall + 1.4, z_top + usb_z]) rotate([90, 0, 0]) usb_dop();
}

module stopjes() {
    for (i = [0, 1]) translate([-top_slots[i][0], i*12 - y1, -(z_top + slot_z + wire_gap)]) schuifje(top_slots[i]);
    translate([0, -16, 0]) usb_dop();
}

// ---------- print als voorbeeld (geen printdeel) ----------
module comp(x, y, sx, sy, h, c) { color(c) translate([x, y, pcb[2]]) cube([sx, sy, h]); }
module voorbeeld_print() {
    color("#1f7a45") difference() {
        rbox(0, 0, pcb[0], pcb[1], pcb[2], pcb_r);
        for (h = holes) translate([h[0], h[1], -1]) cylinder(d = 3.2, h = 4);
    }
    for (x = [11.11, 28.89]) comp(x - 1.25, 49.4, 2.5, 20.3, 8.5, "#222");
    if (sm) {   // verloopprintje met SuperMini
        color("#c9a86a") translate([7, 47, pcb[2] + 11]) cube([23.4, 23, 1.6]);
        for (x = [8.57, 23.81]) color("#222") translate([x - 1.25, 49.4, pcb[2] + 12.6]) cube([2.5, 20.3, 8.5]);
        color("#222") translate([7.2, 48.4, pcb[2] + 23.7]) cube([18, 22.5, 1]);
        color("#ccc") translate([11.7, 64.6, pcb[2] + 24.7]) cube([9, 7.3, 3.2]);
    } else {
        color("#4b2a6b") translate([9.7, 46, pcb[2] + 11]) cube([20.5, 25, 1.1]);
        color("#ccc") translate([15.5, 65.8, pcb[2] + 12.1]) cube([9, 7.3, 3.2]);
        color("#111") translate([13.7, 54, pcb[2] + 12.1]) cube([12.6, 9, 1.6]);
    }
    comp(64.5, 28.4, 19.5, 15.5, 15.8, "#2166c4");              // relais
    comp(89.6, 28.4, 9.8, 15.4, 10.5, "#2e9e57");               // schroefklem
    color("#334") translate([46.2, 21.8, pcb[2]]) cylinder(d = 8, h = 20);
    for (c = [[38, 4], [55, 2], [65, 2], [76, 2]]) comp(c[0] - 1.27, 66.1, c[1]*2.54, 2.54, 17, "#222");  // met stekkertjes
    comp(6.2, 21.5, 15.3, 7.7, 11, "#222");
    comp(26, 21.5, 10.2, 7.7, 11, "#222");
}

// ---------- output ----------
if (part == "all") {
    bodem();
    translate([0, -45, lid_t]) rotate([180, 0, 0]) deksel();
}
else if (part == "bodem") bodem();
else if (part == "deksel") rotate([180, 0, 0]) translate([0, 0, -lid_t]) deksel();
else if (part == "stopjes") stopjes();
else if (part == "stopjes_op_plek") stopjes_op_plek();   // voor de botsingscontrole
else if (part == "assembly" || part == "exploded") {
    color("#555") bodem();
    translate([0, 0, z_pcb + (part == "exploded" ? 35 : 0)]) voorbeeld_print();
    color("#c33") translate([0, part == "exploded" ? 25 : 0, 0]) stopjes_op_plek();
    color("#777") translate([0, 0, H + (part == "exploded" ? 60 : 0)]) deksel();
}
else if (part == "test_print") voorbeeld_print();   // voor de botsingscontrole
