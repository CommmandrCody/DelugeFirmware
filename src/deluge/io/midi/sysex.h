/*
 * Copyright © 2015-2023 Synthstrom Audible Limited
 *
 * This file is part of The Synthstrom Audible Deluge Firmware.
 *
 * The Synthstrom Audible Deluge Firmware is free software: you can redistribute it and/or modify it under the
 * terms of the GNU General Public License as published by the Free Software Foundation,
 * either version 3 of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along with this program.
 * If not, see <https://www.gnu.org/licenses/>.
 */

#pragma once

#include <cstdint>

class MIDICable;
#include "definitions_cxx.hpp"

namespace Debug {

void sysexReceived(MIDICable& cable, uint8_t* data, int32_t len);
void sysexDebugPrint(MIDICable& cable, const char* msg, bool nl);
#ifdef ENABLE_SYSEX_LOAD
void loadPacketReceived(uint8_t* data, int32_t len);
void loadCheckAndRun(uint8_t* data, int32_t len);
#endif

} // namespace Debug

namespace SysEx {

const uint8_t SYSEX_START = 0xF0;
const uint8_t DELUGE_SYSEX_ID_BYTE0 = 0x00;
const uint8_t DELUGE_SYSEX_ID_BYTE1 = 0x21;
const uint8_t DELUGE_SYSEX_ID_BYTE2 = 0x7B;
const uint8_t DELUGE_SYSEX_ID_BYTE3 = 0x01;

const uint8_t SYSEX_UNIVERSAL_NONRT = 0x7E;
const uint8_t SYSEX_UNIVERSAL_RT = 0x7F;
const uint8_t SYSEX_UNIVERSAL_IDENTITY = 0x06;

const uint8_t SYSEX_END = 0xF7;

enum SysexCommands : uint8_t {
	Ping,      // reply with pong
	Popup,     // display info in popup
	HID,       // HID access
	Debug,     // Debugging
	Json,      // Json Request
	JsonReply, // Json Response
	LearnContext =
	    0x4C,          // Chroma: outbound LEARN context event (host renders the docs) — see chroma-schema SCHEMA.md 2.1
	ChordState = 0x43, // Chroma: outbound chord-state push on every NORMAL palette pick (key + voiced notes + ctx)
	ChordApply = 0x44, // Chroma: INBOUND voicing-mod apply (host -> Deluge). Write direction; see hid_sysex.cpp.
	ActiveView = 0x45, // Chroma: outbound active-view push on UI change (host auto-follows: Learn jumps to the screen)
	Transport = 0x47,  // Chroma: outbound transport push - playing, tempo, and where the playhead is.
	                   // "Show me where we are" is the one question a 4-character display cannot
	                   // answer and a second screen exists to.
	KeyboardState = 0x48, // Chroma: outbound keyboard-state push - which layout, what key and scale, and
	                      // the span of notes the grid is currently showing. All eight keyboard
	                      // layouts report as the single view slug "keyboard" over 0x45, so a host had
	                      // no way to tell isomorphic from in-key from piano; and root/scale only
	                      // escaped via 0x43, which fires on harmonic palette picks alone. Cody: "I
	                      // want the mode of the keyboard displayed clearly and the current root
	                      // note/scale selected ... also note the range of notes C1-N".
	GoldKnob = 0x46,      // Chroma: outbound gold-knob push — which knob, the level its LED column shows, and the
	                      // parameter's name. The host's panel header draws the real knobs; without this it had
	                      // nothing to draw them FROM and sat dark on every page but Design.
	DeviceState = 0x4D,   // Chroma: outbound - current track, pad brightness and every Features setting.
	MixerSet = 0x4E,      // Chroma: INBOUND, long form (01 02 4E ...) - set one track's level, mute or solo.
	SongLoad = 0x56, // Chroma: INBOUND, long form (01 02 56 ...) - load a song from SONGS/ by its file name (1.3.149).
	CommandOutcome = 0x4F,  // Chroma: outbound - what became of a command, by its sequence number.
	PanelState = 0x51,      // Chroma: outbound - which button lights are on and which buttons are held.
	PadNotes = 0x52,        // Chroma: outbound - which note each pad of the main grid plays, and how to spell it.
	PadVelocities = 0x53,   // Chroma: outbound - the velocity each pad plays at, where its position decides that.
	KeyboardColumns = 0x54, // Chroma: outbound - what the keyboard's two sidebar columns are set to.
	SampleState = 0x55,     // Chroma: outbound - the sample in focus: file, repeat mode, start, end and loop.
	HeldChord = 0x57,       // Chroma: outbound - the chord being held on the keyboard, named as the display names it.
	MidiInputs = 0x5D,      // Chroma: outbound - the MIDI channel each track listens on (its learned input).
	TrackLevels = 0x60, // Chroma: outbound - each track's LEVEL (0-50), meter and trim, and the MAIN meter (1.3.163).
	ClipGrid = 0x5F,   // Chroma: outbound - Clip view: each row's note, the zoom, the scroll, the bar length (1.3.159).
	ClipStates = 0x5C, // Chroma: outbound - the song's session clips: track, active, armed, soloing (1.3.157).
	TrackSends = 0x5A, // Chroma: outbound - each track's reverb send, 0-50 as its menu shows it (1.3.156).
	PadDelta = 0x5E,   // Chroma: outbound - only the pads that changed since the last grid sent (1.3.134).
	KitRows = 0x58,    // Chroma: outbound - every row of the current kit: name, kind, muted, selected.
	Effects = 0x59,    // Chroma: outbound - the effects of the sound in focus: delay, reverb, mod FX, EQ, arp...
	Health = 0x5B,     // Chroma: outbound - once a second: is the USB audio stream really sending.
	SoundState = 0x4B, // Chroma: outbound sound push - the sound in focus as the instrument holds it: engine,
	                   // oscillator types, both filters, four envelopes and four LFOs. A host draws the
	                   // sound from this instead of from its own copy of a patch.
	MenuContext = 0x4A, // Chroma: outbound menu-context push - which menu is open, the entries the player
	                    // can reach and where the cursor is. 0x45 says only "the sound editor"; this
	                    // is what lets a host follow the instrument through its own menus.
	TrackState = 0x49,  // Chroma: outbound track-list push - every track in the song, with its name,
	                    // colour, USB audio routing and mute/solo/armed state. The Cockpit could
	                    // previously only learn where a track goes over USB by walking into that
	                    // track's menu, one at a time, on a four-character display.
	                    //
	                    // READ-ONLY, deliberately and for now. Setting a track property from the host
	                    // would be the SECOND inbound message this instrument has ever had (0x44 is
	                    // the first and only), and a track property is persistent song state rather
	                    // than a momentary gesture - so "last write wins" is not obviously the right
	                    // rule the way it is for a chord. Read first; the write is a separate
	                    // decision with its own conflict rule.
	Pong = 0x7F         // Pong reply
};

} // namespace SysEx
