# BLE sensor node

The SparkFun Thing Plus ESP32-C6 runs the node firmware and publishes temperature and flow readings over BLE. The FeatherWing adds the interfaces for the YF-G1 flow meter and clip-on pipe temperature probes.

See the [device BOM](BOM.md) for the parts needed to build and install one node.

Open the [FeatherWing project](pcb/esp32-c6-featherwing/esp32-c6-featherwing.kicad_pro) in KiCad 10. The two-layer prototype layout includes the Thing Plus headers, switched 5 V supply, protected meter pulse input, filtered ADS1015 inputs, and a header for a local wake button. J8 selects between 3.3 V rail sensing and a fourth analog input. The board still needs a physical stack-fit and bring-up check. See the [board requirements](pcb/esp32-c6-featherwing/requirements.md) for layout and assembly details and the [system architecture](../../docs/architecture.md) for how the node fits into the system.
