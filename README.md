# DUKE DIZI VST3

Chinese dizi / xiao SoundFont instrument for Windows x64, intended for direct use in FL Studio as a VST3.

## Build status

The source project and Windows GitHub Actions workflow are being staged. The build requires the SoundFont file at the exact path:

`Assets/CWS_DiZi_Free.sf2`

Do not run the workflow until that file has been uploaded. The SF2 is embedded into the plugin at compile time, so end users will not need a separate SoundFont player or sample path.

## Build locally (Windows)

Requirements: Visual Studio 2022 C++ workload, CMake 3.22+, Git, and internet access for JUCE / TinySoundFont dependency retrieval.

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release --target DUKE_DIZI_VST3 DUKE_DIZI_Standalone
```

The VST3 bundle is produced under `build/DUKE_DIZI_artefacts/Release/VST3/DUKE DIZI.vst3`. Copy the bundle to `C:\Program Files\Common Files\VST3` and rescan plugins in FL Studio.

## Notes

- Initial implementation includes 11 selectable SF2 presets, MIDI note handling, pitch wheel / controllers, output level, reverb and chorus controls.
- This project has not yet passed a Windows CI build. Do not treat the plugin as release-ready until GitHub Actions succeeds and the resulting VST3 is tested in FL Studio.
- JUCE licensing and the SF2 redistribution / commercial-use rights must be checked before distributing a closed-source or commercial plugin.
- Retain TinySoundFont's upstream licence and notices when distributing.
