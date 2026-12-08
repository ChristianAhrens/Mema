---
name: audio-and-protocol
description: Changes to MemaProcessor audio processing, plug-in hosting, the TCP protocol, discovery, client state sync, headless CLI or ADM-OSC.
---

# Audio processing and client protocol

## Signal chain
Input -> input mutes -> input metering -> [plug-in "Pre"] -> crosspoint matrix -> [plug-in "Post"] -> output mutes -> output metering -> output. Documented in the README; update it if this changes.

## Channel counts
- Never assume a fixed maximum: devices may offer 128 channels and more, and users deactivate channels or switch devices at runtime.
- Plug-in "Pre": inputs and outputs sized to the device **input** count. "Post": to the device **output** count. Offer every `AudioChannelSet` that fits.
- Re-prepare the plug-in and buffers on device, channel or pre/post changes; test shrinking channel counts and a missing device (plug-in selection and parameter config must survive).

## Real-time and threads
- No allocation, locking or UI work on the audio thread. Data for UI and network leaves it through the message queue.
- Never rely on the Mema UI existing: state sent to clients must be correct in menu bar and `--headless` operation.

## State consistency
- Every value (crosspoints, mutes, plug-in enabled/post, parameters, their order) must round-trip between Mema UI, headless CLI, config XML and **all** connected clients, including a newly connecting one. A new client must not reset the others.
- Loading another plug-in clears the old parameter state everywhere.

## Protocol
- Custom TCP protocol (`Source/MemaProcessor/MemaMessages.h`, `ProtocolHandshake.h`) with own UDP discovery (not mDNS). Group new data by meaning into message types, mind bandwidth, treat received data as untrusted (bounds-check indices), and add serialisation tests. Mema.Mo's waveform needs signal data, so do not drop it without a replacement.
- OSC/ADM-OSC is only the interoperability interface, not the internal backbone.

## Interfaces to keep in step
`--headless` exposes what the UI can configure (`Source/HeadlessCLIMenu`), menu-driven, on Windows, macOS and Linux.
