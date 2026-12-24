# Phase 3: the finger

**Status: planned. There are no finger design files yet.** The design starts once the Phase 2 results show which materials and settings to use.

## The idea

Print a stiff, rigid interior ("bones") and a soft, flexible exterior ("skin") together, in one piece, on a multimaterial printer.

- **Grip:** soft skin conforms to an object while the rigid bones back it up.
- **Durability:** it bends through the flexible material, so there are no hinges or pins to wear out.
- **Accessibility:** it prints in place, with little to no assembly.
- **Cost:** it can be copied quickly and cheaply on a 3D printer.

A cord (tendon) pulls the finger closed. These are design goals. They still have to be proven on a finished finger.

## The prototype: a 3rd thumb (December 2023)

I first built this skin-and-bones structure as a wearable third thumb, with a TPU skin over PLA bones, on a dual-extruder Snapmaker A350. The files are in the [3rd-Thumb repository](https://github.com/Makers-Mastery/3rd-Thumb) (MIT).

<img src="../images/prototype-3rd-thumb.jpg" alt="The 3rd thumb prototype worn on a hand" width="420">

![Slicer cross-section of the 3rd thumb, with bones in yellow and skin in red](../images/prototype-3rd-thumb-cross-section.jpg)

It showed that the structure works. It isn't optimized, and it isn't a replacement finger. Oozing from the idle nozzle on a dual extruder made it slow to improve, which is why the project moved to a toolchanger.

## Plan

1. Choose the skin material, bone material and print settings from the Phase 2 results.
2. Test finger-scale joints in repeated bending. A straight pull doesn't represent how a finger is loaded.
3. Design the finger with its dimensions driven by a small set of hand measurements, ready for Phase 4.
4. Fit it and improve it with people who have partial finger amputations.

## Open questions

- How does the bond between skin and bone hold up over thousands of bends?
- What socket shape stays comfortable as the residual finger changes size through the day?
- Which skin materials have documented skin-contact testing?

## Inspiration

- [Third Thumb](https://www.daniclodedesign.com/thethirdthumb) by Dani Clode inspired the prototype. Its files aren't public, and none were used.
- [Knick's Finger](https://www.thingiverse.com/thing:1340624) by Knick is a design reference for a body-powered finger. None of its files or code are used or included here.

## License

The finger design will be released under an open license, currently planned to be [CERN-OHL-W v2](../LICENSES/CERN-OHL-W-2.0.txt).
