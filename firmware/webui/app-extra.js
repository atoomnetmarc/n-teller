// n-teller - 7-segment hero, counter and chip cards, and a settings tab for MQTT and the segment color.
(function () {
  "use strict";

  var SVG_NS = "http://www.w3.org/2000/svg";
  // Bit order is g, f, e, d, c, b, a, dp; dp is bit 7 as in MaxLedControl.
  var SEGMENT_NAMES = ["g", "f", "e", "d", "c", "b", "a", "dp"];
  // Segment outlines traced from the Luckylight KW1-2301AVB datasheet.
  // Coordinates are in potrace units (0.1 pt, y flipped).
  var SEGMENT_PATHS = {
    a: "M3065 13925 c-60 -12 -140 -35 -178 -49 -133 -51 -337 -164 -337 -187 0 -5 30 -44 68 -87 37 -44 246 -291 465 -551 l399 -471 2575 0 2575 0 292 243 c160 134 406 340 546 457 140 117 268 224 285 238 l30 25 -75 69 c-177 164 -394 273 -627 318 -107 20 -129 20 -3008 19 l-2900 0 -110 -24z",
    f: "M2395 13548 c-118 -128 -216 -294 -274 -466 -16 -48 -967 -5374 -974 -5453 -1 -13 527 -655 566 -687 10 -9 24 -2 63 31 27 24 209 178 404 342 195 164 358 301 362 304 5 4 62 310 127 681 609 3439 741 4189 741 4206 0 10 -34 60 -76 109 -42 50 -163 194 -270 320 -106 127 -235 280 -286 341 -51 60 -137 163 -191 227 -54 64 -104 117 -112 117 -7 0 -43 -33 -80 -72z",
    b: "M9793 13437 c-34 -30 -271 -228 -868 -727 -115 -96 -218 -182 -228 -190 -14 -12 -46 -176 -162 -835 -79 -451 -273 -1551 -430 -2444 -245 -1394 -283 -1626 -272 -1640 8 -9 135 -162 282 -341 147 -179 269 -327 271 -329 5 -5 835 690 840 703 2 6 198 1107 435 2446 l432 2435 1 175 c1 136 -3 194 -18 260 -23 106 -67 233 -113 325 -33 65 -118 195 -128 195 -3 0 -22 -15 -42 -33z",
    g: "M2448 7423 c-254 -212 -620 -519 -647 -540 l-23 -19 289 -344 289 -345 2566 -3 2566 -2 34 27 c237 196 798 677 796 683 -2 4 -130 159 -286 344 l-284 336 -2569 0 -2569 0 -162 -137z",
    e: "M1321 6481 c-210 -176 -396 -331 -412 -344 l-30 -24 -429 -2424 c-235 -1333 -433 -2478 -439 -2545 -27 -280 39 -550 193 -787 39 -62 61 -87 71 -83 24 9 1155 957 1155 968 0 5 97 561 215 1236 119 675 310 1764 425 2420 116 657 210 1203 210 1215 0 12 -13 35 -29 52 -16 16 -142 165 -281 330 -139 165 -256 301 -260 303 -4 2 -179 -141 -389 -317z",
    c: "M7985 6474 c-214 -179 -400 -334 -413 -344 -21 -17 -31 -65 -117 -552 -52 -293 -245 -1390 -430 -2437 -184 -1047 -335 -1907 -335 -1911 0 -5 105 -134 233 -287 594 -710 689 -823 698 -829 13 -8 86 62 143 136 113 148 190 298 232 454 13 50 236 1289 495 2754 460 2605 470 2663 452 2685 -80 101 -556 657 -561 656 -4 0 -182 -147 -397 -325z",
    d: "M1154 893 c-667 -558 -819 -686 -823 -695 -5 -14 62 -80 145 -144 l70 -54 3474 0 3473 0 33 21 c19 11 32 25 29 30 -4 5 -130 156 -282 336 -152 181 -360 428 -462 550 l-186 223 -2576 0 -2575 0 -320 -267z",
  };
  var SEGMENT_DP = { cx: 9500, cy: 800, r: 750 };

  // BEGIN GENERATED SEGMENT GLYPHS
  var SEGMENT_PATTERNS = [
    0x00, 0xB0, 0x22, 0x3F, 0x5B, 0xA5, 0x31, 0x02,
    0x4A, 0x68, 0x42, 0x07, 0x04, 0x01, 0x80, 0x25,
    0x7E, 0x30, 0x6D, 0x79, 0x33, 0x5B, 0x5F, 0x70,
    0x7F, 0x7B, 0x48, 0x58, 0x43, 0x09, 0x61, 0xE5,
    0x7D, 0x77, 0x1F, 0x4E, 0x3D, 0x4F, 0x47, 0x5E,
    0x37, 0x06, 0x3C, 0x57, 0x0E, 0x54, 0x76, 0x7E,
    0x67, 0x6B, 0x66, 0x5B, 0x0F, 0x3E, 0x3E, 0x2A,
    0x37, 0x3B, 0x6D, 0x4E, 0x13, 0x78, 0x62, 0x08,
    0x20, 0x7D, 0x1F, 0x0D, 0x3D, 0x6F, 0x47, 0x7B,
    0x17, 0x04, 0x18, 0x57, 0x06, 0x14, 0x15, 0x1D,
    0x67, 0x73, 0x05, 0x5B, 0x0F, 0x1C, 0x1C, 0x14,
    0x37, 0x3B, 0x6D, 0x31, 0x06, 0x07, 0x40, 0x00,
  ];
  // END GENERATED SEGMENT GLYPHS

  var COLORS = {
    blue: "#3b82f6",
    green: "#22c55e",
    jade: "#14b8a6",
    orange: "#f97316",
    red: "#ef4444",
    yellow: "#eab308",
    white: "#f8fafc",
    amber: "#f59e0b",
  };

  var digits = [];

  function SevenSegmentDigit(options) {
    var svg = document.createElementNS(SVG_NS, "svg");
    svg.setAttribute("viewBox", "0 0 1020 1400");
    svg.setAttribute("class", "segment-digit" + (options && options.className ? " " + options.className : ""));

    var group = document.createElementNS(SVG_NS, "g");
    group.setAttribute("transform", "translate(0 1400) scale(0.1 -0.1)");
    svg.appendChild(group);

    var segments = {};
    SEGMENT_NAMES.forEach(function (name) {
      var node;
      if (name === "dp") {
        node = document.createElementNS(SVG_NS, "circle");
        node.setAttribute("cx", SEGMENT_DP.cx);
        node.setAttribute("cy", SEGMENT_DP.cy);
        node.setAttribute("r", SEGMENT_DP.r);
      } else {
        node = document.createElementNS(SVG_NS, "path");
        node.setAttribute("d", SEGMENT_PATHS[name]);
      }
      node.setAttribute("class", "segment segment-" + name);
      group.appendChild(node);
      segments[name] = node;
    });

    var api = {
      element: svg,
      setPattern: function (pattern) {
        SEGMENT_NAMES.forEach(function (name, bit) {
          segments[name].classList.toggle("on", Boolean(pattern & (1 << bit)));
        });
        return api;
      },
      setChar: function (character) {
        var index = character ? character.charCodeAt(0) - 32 : 0;
        var pattern = index >= 0 && index < SEGMENT_PATTERNS.length ? SEGMENT_PATTERNS[index] : 0;
        return api.setPattern(pattern);
      },
      setDecimalPoint: function (on) {
        segments.dp.classList.toggle("on", Boolean(on));
        return api;
      },
      setColor: function (color) {
        svg.style.setProperty("--segment-on", color);
        return api;
      },
    };
    return api;
  }

  function byId(id) {
    return document.getElementById(id);
  }

  function buildDigits(grid) {
    for (var i = 0; i < 4; i++) {
      var digit = SevenSegmentDigit({ className: "digit-compact" });
      grid.appendChild(digit.element);
      digits.push(digit);
    }
  }

  function applyCounter(s) {
    DevicePortal.setText("counter-checked-in", s.checkedIn);
    DevicePortal.setText("counter-space-state", s.spaceState);
    DevicePortal.setText("counter-mqtt", s.mqttConnected ? "connected" : "disconnected");

    var text = String(s.display || "");
    var color = COLORS[s.displayColor] || COLORS.blue;
    for (var i = 0; i < digits.length; i++) {
      digits[i].setChar(text.charAt(i)).setColor(color);
    }
    if (digits.length > 0) {
      digits[digits.length - 1].setDecimalPoint(s.spaceState !== "open");
    }

    var select = document.getElementById("display-color");
    if (select && s.displayColor && select.value !== s.displayColor) {
      select.value = s.displayColor;
    }
  }

  function wireColorSelect() {
    var select = document.getElementById("display-color");
    if (!select) return;
    select.addEventListener("change", function () {
      var body = new URLSearchParams();
      body.append("color", select.value);
      fetch("/api/display-color", { method: "POST", body: body })
        .then(function (response) {
          if (!response.ok) throw new Error("save failed");
          DevicePortal.toast("Segment color saved");
        })
        .catch(function () {
          DevicePortal.toast("Save failed", true);
        });
    });
  }

  function loadSettings() {
    fetch("/api/settings")
      .then(function (r) {
        return r.json();
      })
      .then(function (s) {
        byId("mqtt-broker").value = s.mqttBroker;
        byId("mqtt-port").value = s.mqttPort;
        byId("mqtt-checked-in-topic").value = s.mqttCheckedInTopic;
        byId("mqtt-state-topic").value = s.mqttStateTopic;
      });
  }

  function saveSettings(e) {
    e.preventDefault();
    var body = new URLSearchParams({
      mqttBroker: byId("mqtt-broker").value.trim(),
      mqttPort: byId("mqtt-port").value.trim(),
      mqttCheckedInTopic: byId("mqtt-checked-in-topic").value.trim(),
      mqttStateTopic: byId("mqtt-state-topic").value.trim(),
    });
    fetch("/api/settings", { method: "POST", body: body }).then(function (r) {
      DevicePortal.toast(r.ok ? "MQTT settings saved" : r.status === 401 ? "Locked" : "Save failed", !r.ok);
    });
  }

  function loadChipInfo() {
    fetch("/api/device")
      .then(function (r) {
        return r.json();
      })
      .then(function (d) {
        DevicePortal.setText("chip-id", d.chipId);
        DevicePortal.setText("chip-core", d.core);
        DevicePortal.setText("chip-sdk", d.sdk);
        DevicePortal.setText("chip-flash", Math.round(d.flash / 1024) + " KiB");
        DevicePortal.setText("chip-reset", d.reset);
      });
  }

  var hero = document.createElement("div");
  hero.innerHTML = '<div class="segment-grid"></div>';
  buildDigits(hero.firstChild);
  DevicePortal.setHero(hero);

  var counterCard = document.createElement("div");
  counterCard.innerHTML =
    "<h2>Counter</h2>" +
    '<dl class="info-rows">' +
    '<dt>Checked in</dt><dd id="counter-checked-in">--</dd>' +
    '<dt>Space state</dt><dd id="counter-space-state">--</dd>' +
    '<dt>MQTT</dt><dd id="counter-mqtt">--</dd>' +
    "</dl>";
  DevicePortal.addCard(counterCard);

  var chipCard = document.createElement("div");
  chipCard.innerHTML =
    "<h2>Chip</h2>" +
    '<dl class="info-rows">' +
    '<dt>Chip ID</dt><dd id="chip-id">--</dd>' +
    '<dt>Core</dt><dd id="chip-core">--</dd>' +
    '<dt>SDK</dt><dd id="chip-sdk">--</dd>' +
    '<dt>Flash</dt><dd id="chip-flash">--</dd>' +
    '<dt>Last reset</dt><dd id="chip-reset">--</dd>' +
    "</dl>";
  DevicePortal.addCard(chipCard);
  loadChipInfo();

  DevicePortal.registerTab({
    id: "nteller",
    label: "n-teller",
    access: "settings",
    html:
      '<form id="settings-form" class="card" autocomplete="off">' +
      "<h2>MQTT</h2>" +
      '<label for="mqtt-broker">Broker host</label>' +
      '<input type="text" id="mqtt-broker" maxlength="64" required />' +
      '<label for="mqtt-port">Port</label>' +
      '<input type="text" id="mqtt-port" inputmode="numeric" maxlength="5" required />' +
      '<label for="mqtt-checked-in-topic">Checked-in topic</label>' +
      '<input type="text" id="mqtt-checked-in-topic" maxlength="64" required />' +
      '<label for="mqtt-state-topic">Space state topic</label>' +
      '<input type="text" id="mqtt-state-topic" maxlength="64" required />' +
      '<button type="submit" class="btn primary">Save MQTT</button>' +
      "</form>" +
      '<div class="card">' +
      "<h2>Display</h2>" +
      '<label for="display-color">Segment color</label>' +
      '<select id="display-color">' +
      '<option value="blue">Blue</option>' +
      '<option value="green">Green</option>' +
      '<option value="jade">Jade green</option>' +
      '<option value="orange">Orange</option>' +
      '<option value="red">Red</option>' +
      '<option value="yellow">Yellow</option>' +
      '<option value="white">White</option>' +
      '<option value="amber">Amber</option>' +
      "</select>" +
      "</div>",
    init: function () {
      byId("settings-form").addEventListener("submit", saveSettings);
      wireColorSelect();
      loadSettings();
    },
    state: applyCounter,
  });
})();
