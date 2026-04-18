# GrainMaster
The king of all granulators

This project features a GrainMasterProcessor which will own a GrainShifterProcessor, and eventually others like GrainEmitterProcessor. 
The `GrainMasterProcessor` will be the main pluginprocessor, and will own a processor graph which inserts `GrainShifterProcessor` and future processors as nodes.

Use the RD_ProcessorSwitcher in RD submodule as guide.
