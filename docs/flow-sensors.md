# Flow sensor candidates

The planned measurement points are the inlet and outlet. The BLE node must be able to read at least one flow sensor. The YF-G1 is the candidate identified so far.

| Candidate | Status | Interface and fit |
| --- | --- | --- |
| YF-G1 | Leading candidate for inlet and outlet | Inline Hall-effect pulse meter. One manufacturer lists G1 threads and a nominal 2–100 L/min range. The node design assumes switched 5 V power and a protected pulse input. [Manufacturer catalog, p. 5](https://controlbama.com/wp-content/uploads/2025/01/%D9%81%D9%84%D9%88%D9%85%D8%AA%D8%B1-%D8%AA%D9%88%D8%B1%D8%A8%DB%8C%D9%86%DB%8C-%D9%BE%D9%84%D8%A7%D8%B3%D8%AA%DB%8C%DA%A9%DB%8C.pdf#page=5) |

## What to verify

- Record the supplier, exact part, and datasheet for the unit under test. Check thread and fitting compatibility, water temperature and pressure ratings, and the expected flow range at each measurement point.
- Measure current draw and scope the delivered meter's pulse line with a 5 V supply and R14 omitted. If the signal has no reliable high level, repeat with a pull-up to the switched meter supply and confirm the sensor can sink the chosen pull-up current. Seeed's G1 example uses a 10 kΩ pull-up and lists a high above 4.5 V at a 5 V supply. A high-level voltage alone does not distinguish a driven output from a pulled-up output. [Seeed G1 wiring example and output table](https://wiki.seeedstudio.com/G1_Water_Flow_Sensor/)
- Check how long the output takes to settle after power-on. Measure pulses per liter against a known volume and verify whether the proposed sampling window captures low flow reliably.
