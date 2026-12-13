//
//  main.cpp
//  BlackHoleTests
//
//  Created by Devin Roth on 2022-06-16.
//

#include <stdio.h>


#define kDevice_HasInput false
#define kDevice_HasOutput true

#include "../BlackHole/BlackHole.c"



int main(int argc, const char * argv[]) {
    
#pragma unused(argc, argv)
    // insert code here...
    
    UInt32 size;
    UInt32* data;
    AudioObjectPropertyAddress address;
    
    // Owned Objects
    address.mSelector = kAudioObjectPropertyOwnedObjects;
    address.mScope = kAudioObjectPropertyScopeGlobal;
    assert(BlackHole_HasProperty(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address));

    BlackHole_GetPropertyDataSize(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, &size);
    assert(size == 20);
    
    address.mScope = kAudioObjectPropertyScopeInput;
    BlackHole_GetPropertyDataSize(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, &size);
    assert(size == 0);
    
    data = calloc(size ? size : sizeof(UInt32), 1);
    BlackHole_GetPropertyData(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, size, &size, data);
    assert(data[0] == 0);
    free(data);
    
    address.mScope = kAudioObjectPropertyScopeOutput;
    BlackHole_GetPropertyDataSize(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, &size);
    assert(size == 16);
    
    data = calloc(size ? size : sizeof(UInt32), 1);
    BlackHole_GetPropertyData(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, size, &size, data);
    assert(data[0] == 7);
    assert(data[1] == 8);
    assert(data[2] == 9);
    free(data);
    
    // Streams
    address.mSelector = kAudioDevicePropertyStreams;
    address.mScope = kAudioObjectPropertyScopeGlobal;
    assert(BlackHole_HasProperty(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address));

    BlackHole_GetPropertyDataSize(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, &size);
    assert(size == 4);
    
    address.mScope = kAudioObjectPropertyScopeInput;
    BlackHole_GetPropertyDataSize(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, &size);
    assert(size == 0);
    
    data = calloc(size ? size : sizeof(UInt32), 1);
    BlackHole_GetPropertyData(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, size, &size, data);
    assert(data[0] == 0);
    free(data);
    
    address.mScope = kAudioObjectPropertyScopeOutput;
    BlackHole_GetPropertyDataSize(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, &size);
    assert(size == 4);
    
    data = calloc(size ? size : sizeof(UInt32), 1);
    BlackHole_GetPropertyData(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, size, &size, data);
    assert(data[0] == 7);
    free(data);
    
    
    // Controls
    address.mSelector = kAudioClockDevicePropertyControlList;
    address.mScope = kAudioObjectPropertyScopeGlobal;
    assert(BlackHole_HasProperty(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address));

    BlackHole_GetPropertyDataSize(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, &size);
    assert(size == 12);
    
    address.mScope = kAudioObjectPropertyScopeInput;
    BlackHole_GetPropertyDataSize(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, &size);
    assert(size == 0);
    
    data = calloc(size ? size : sizeof(UInt32), 1);
    BlackHole_GetPropertyData(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, size, &size, data);
    assert(data[0] == 0);
    free(data);
    
    address.mScope = kAudioObjectPropertyScopeOutput;
    BlackHole_GetPropertyDataSize(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, &size);
    assert(size == 8);
    
    data = calloc(size ? size : sizeof(UInt32), 1);
    BlackHole_GetPropertyData(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, size, &size, data);
    assert(data[0] == 8);
    assert(data[1] == 9);
    free(data);

    

    
    // Control list with pitch hidden (default): clock source is the third control
    address.mSelector = kAudioClockDevicePropertyControlList;
    address.mScope = kAudioObjectPropertyScopeGlobal;
    BlackHole_GetPropertyDataSize(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, &size);
    assert(size == 12);
    data = calloc(size ? size : sizeof(UInt32), 1);
    BlackHole_GetPropertyData(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, size, &size, data);
    assert(data[0] == 8);
    assert(data[1] == 9);
    assert(data[2] == 11);
    free(data);
    
    // Ring buffer guards: NULL ring and oversized cycles are rejected, normal cycle works
    assert(gRingBuffer == NULL);
    AudioServerPlugInIOCycleInfo cycle = {0};
    Float32 ioIn[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    Float32 ioOut[8] = {0};
    assert(BlackHole_DoIOOperation(gAudioServerPlugInDriverRef, kObjectID_Device, kObjectID_Stream_Output, 0, kAudioServerPlugInIOOperationWriteMix, 4, &cycle, ioIn, NULL) != 0);
    assert(BlackHole_DoIOOperation(gAudioServerPlugInDriverRef, kObjectID_Device, kObjectID_Stream_Output, 0, kAudioServerPlugInIOOperationWriteMix, 4, NULL, ioIn, NULL) != 0);
    gRingBuffer = calloc(kRing_Buffer_Frame_Size * kNumber_Of_Channels, sizeof(Float32));
    assert(gRingBuffer != NULL);
    assert(BlackHole_DoIOOperation(gAudioServerPlugInDriverRef, kObjectID_Device, kObjectID_Stream_Output, 0, kAudioServerPlugInIOOperationWriteMix, kRing_Buffer_Frame_Size + 1, &cycle, ioIn, NULL) != 0);
    assert(BlackHole_DoIOOperation(gAudioServerPlugInDriverRef, kObjectID_Device, kObjectID_Stream_Input, 0, kAudioServerPlugInIOOperationReadInput, kRing_Buffer_Frame_Size + 1, &cycle, ioOut, NULL) != 0);
    assert(BlackHole_DoIOOperation(gAudioServerPlugInDriverRef, kObjectID_Device, kObjectID_Stream_Output, 0, kAudioServerPlugInIOOperationWriteMix, 4, &cycle, ioIn, NULL) == 0);
    assert(BlackHole_DoIOOperation(gAudioServerPlugInDriverRef, kObjectID_Device, kObjectID_Stream_Input, 0, kAudioServerPlugInIOOperationReadInput, 4, &cycle, ioOut, NULL) == 0);
    assert(ioOut[0] == 1 && ioOut[3] == 4);
    // Second writer in the same cycle (mirror device) adds instead of replacing
    Float32 ioIn2[8] = {100, 100, 100, 100, 100, 100, 100, 100};
    assert(BlackHole_DoIOOperation(gAudioServerPlugInDriverRef, kObjectID_Device2, kObjectID_Stream_Output, 0, kAudioServerPlugInIOOperationWriteMix, 4, &cycle, ioIn2, NULL) == 0);
    assert(BlackHole_DoIOOperation(gAudioServerPlugInDriverRef, kObjectID_Device, kObjectID_Stream_Input, 0, kAudioServerPlugInIOOperationReadInput, 4, &cycle, ioOut, NULL) == 0);
    assert(ioOut[0] == 101 && ioOut[3] == 104);
    free(gRingBuffer);
    gRingBuffer = NULL;
    
    // Plug-in owned objects are Box then Device
    address.mSelector = kAudioObjectPropertyOwnedObjects;
    address.mScope = kAudioObjectPropertyScopeGlobal;
    address.mElement = kAudioObjectPropertyElementMain;
    BlackHole_GetPropertyDataSize(gAudioServerPlugInDriverRef, kObjectID_PlugIn, 0, &address, 0, NULL, &size);
    assert(size == 8);
    data = calloc(size ? size : sizeof(UInt32), 1);
    BlackHole_GetPropertyData(gAudioServerPlugInDriverRef, kObjectID_PlugIn, 0, &address, 0, NULL, size, &size, data);
    assert(data[0] == kObjectID_Box);
    assert(data[1] == kObjectID_Device);
    free(data);
    
    // UID translation with correctly sized qualifier reaches the devices
    CFStringRef deviceUID = get_device_uid();
    CFStringRef qualifier = deviceUID;
    AudioObjectID translated = 999;
    address.mSelector = kAudioPlugInPropertyTranslateUIDToDevice;
    assert(BlackHole_GetPropertyData(gAudioServerPlugInDriverRef, kObjectID_PlugIn, 0, &address, sizeof(CFStringRef), &qualifier, sizeof(translated), &size, &translated) == 0);
    assert(translated == kObjectID_Device);
    CFRelease(deviceUID);
    CFStringRef boxUID = get_box_uid();
    CFStringRef boxQualifier = boxUID;
    translated = 999;
    address.mSelector = kAudioPlugInPropertyTranslateUIDToBox;
    assert(BlackHole_GetPropertyData(gAudioServerPlugInDriverRef, kObjectID_PlugIn, 0, &address, sizeof(CFStringRef), &boxQualifier, sizeof(translated), &size, &translated) == 0);
    assert(translated == kObjectID_Box);
    CFRelease(boxUID);
    
    // Non-finite volume/pitch values are rejected and leave state unchanged
    UInt32 numberChanged = 0;
    AudioObjectPropertyAddress changedAddresses[2];
    Float32 nanValue = nanf("");
    address.mSelector = kAudioLevelControlPropertyScalarValue;
    assert(BlackHole_SetControlPropertyData(gAudioServerPlugInDriverRef, kObjectID_Volume_Output_Master, 0, &address, 0, NULL, sizeof(Float32), &nanValue, &numberChanged, changedAddresses) != 0);
    address.mSelector = kAudioLevelControlPropertyDecibelValue;
    assert(BlackHole_SetControlPropertyData(gAudioServerPlugInDriverRef, kObjectID_Volume_Output_Master, 0, &address, 0, NULL, sizeof(Float32), &nanValue, &numberChanged, changedAddresses) != 0);
    address.mSelector = kAudioStereoPanControlPropertyValue;
    assert(BlackHole_SetControlPropertyData(gAudioServerPlugInDriverRef, kObjectID_Pitch_Adjust, 0, &address, 0, NULL, sizeof(Float32), &nanValue, &numberChanged, changedAddresses) != 0);
    assert(gVolume_Input_Master_Value == 1.0);
    assert(gVolume_Output_Master_Value == 1.0);
    assert(gPitch_Adjust == 0.5);
    
    // Start/Stop pairing: underflow rejected, ring freed only when count reaches zero
    assert(BlackHole_StopIO(gAudioServerPlugInDriverRef, kObjectID_Device, 0) != 0);
    assert(BlackHole_StartIO(gAudioServerPlugInDriverRef, kObjectID_Device, 0) == 0);
    assert(gRingBuffer != NULL);
    assert(BlackHole_StartIO(gAudioServerPlugInDriverRef, kObjectID_Device2, 0) == 0);
    assert(BlackHole_StopIO(gAudioServerPlugInDriverRef, kObjectID_Device, 0) == 0);
    assert(gRingBuffer != NULL);
    assert(BlackHole_StopIO(gAudioServerPlugInDriverRef, kObjectID_Device2, 0) == 0);
    assert(gRingBuffer == NULL);
    assert(BlackHole_StopIO(gAudioServerPlugInDriverRef, kObjectID_Device2, 0) != 0);
    
    // Scalar/decibel conversions agree with the value properties (0.5 scalar = -32 dB)
    Float32 convertedValue = 0.5f;
    UInt32 convertedSize = 0;
    address.mSelector = kAudioLevelControlPropertyConvertScalarToDecibels;
    address.mScope = kAudioObjectPropertyScopeGlobal;
    address.mElement = kAudioObjectPropertyElementMain;
    assert(BlackHole_GetControlPropertyData(gAudioServerPlugInDriverRef, kObjectID_Volume_Output_Master, 0, &address, 0, NULL, sizeof(Float32), &convertedSize, &convertedValue) == 0);
    assert(convertedValue == -32.0f);
    convertedValue = -48.0f;
    address.mSelector = kAudioLevelControlPropertyConvertDecibelsToScalar;
    assert(BlackHole_GetControlPropertyData(gAudioServerPlugInDriverRef, kObjectID_Volume_Output_Master, 0, &address, 0, NULL, sizeof(Float32), &convertedSize, &convertedValue) == 0);
    assert(convertedValue == 0.25f);
    
    // Input and output volume/mute are independent; output volume scales writes, input mute silences reads
    Float32 halfValue = 0.5f;
    Float32 oneValue = 1.0f;
    address.mSelector = kAudioLevelControlPropertyScalarValue;
    assert(BlackHole_SetControlPropertyData(gAudioServerPlugInDriverRef, kObjectID_Volume_Output_Master, 0, &address, 0, NULL, sizeof(Float32), &halfValue, &numberChanged, changedAddresses) == 0);
    assert(gVolume_Output_Master_Value != 1.0f);
    assert(gVolume_Input_Master_Value == 1.0f);
    gRingBuffer = calloc(kRing_Buffer_Frame_Size * kNumber_Of_Channels, sizeof(Float32));
    assert(gRingBuffer != NULL);
    Float32 ioHundred[8] = {100, 100, 100, 100, 100, 100, 100, 100};
    Float32 ioScaled[8] = {0};
    assert(BlackHole_DoIOOperation(gAudioServerPlugInDriverRef, kObjectID_Device, kObjectID_Stream_Output, 0, kAudioServerPlugInIOOperationWriteMix, 4, &cycle, ioHundred, NULL) == 0);
    assert(BlackHole_DoIOOperation(gAudioServerPlugInDriverRef, kObjectID_Device, kObjectID_Stream_Input, 0, kAudioServerPlugInIOOperationReadInput, 4, &cycle, ioScaled, NULL) == 0);
    assert(fabsf(ioScaled[0] - 2.5119f) < 0.01f);
    assert(BlackHole_SetControlPropertyData(gAudioServerPlugInDriverRef, kObjectID_Volume_Output_Master, 0, &address, 0, NULL, sizeof(Float32), &oneValue, &numberChanged, changedAddresses) == 0);
    address.mSelector = kAudioBooleanControlPropertyValue;
    UInt32 muteOnValue = 1;
    assert(BlackHole_SetControlPropertyData(gAudioServerPlugInDriverRef, kObjectID_Mute_Input_Master, 0, &address, 0, NULL, sizeof(UInt32), &muteOnValue, &numberChanged, changedAddresses) == 0);
    assert(gMute_Input_Master_Value && !gMute_Output_Master_Value);
    ioScaled[0] = 999;
    assert(BlackHole_DoIOOperation(gAudioServerPlugInDriverRef, kObjectID_Device, kObjectID_Stream_Input, 0, kAudioServerPlugInIOOperationReadInput, 4, &cycle, ioScaled, NULL) == 0);
    assert(ioScaled[0] == 0);
    free(gRingBuffer);
    gRingBuffer = NULL;
    
    // Stale reads after silence return zeros (no replayed audio); the next write is heard cleanly
    UInt32 muteOffValue = 0;
    address.mSelector = kAudioBooleanControlPropertyValue;
    assert(BlackHole_SetControlPropertyData(gAudioServerPlugInDriverRef, kObjectID_Mute_Input_Master, 0, &address, 0, NULL, sizeof(UInt32), &muteOffValue, &numberChanged, changedAddresses) == 0);
    gRingBuffer = calloc(kRing_Buffer_Frame_Size * kNumber_Of_Channels, sizeof(Float32));
    assert(gRingBuffer != NULL);
    AudioServerPlugInIOCycleInfo staleCycle = {0};
    Float32 staleIn[8] = {7, 7, 7, 7, 7, 7, 7, 7};
    Float32 staleOut[8] = {9, 9, 9, 9, 9, 9, 9, 9};
    staleCycle.mOutputTime.mSampleTime = 5000;
    staleCycle.mInputTime.mSampleTime = 5000;
    assert(BlackHole_DoIOOperation(gAudioServerPlugInDriverRef, kObjectID_Device, kObjectID_Stream_Output, 0, kAudioServerPlugInIOOperationWriteMix, 4, &staleCycle, staleIn, NULL) == 0);
    staleCycle.mInputTime.mSampleTime = 6000;
    assert(BlackHole_DoIOOperation(gAudioServerPlugInDriverRef, kObjectID_Device, kObjectID_Stream_Input, 0, kAudioServerPlugInIOOperationReadInput, 4, &staleCycle, staleOut, NULL) == 0);
    assert(staleOut[0] == 0 && staleOut[3] == 0);
    staleCycle.mOutputTime.mSampleTime = 6000;
    Float32 freshIn[8] = {3, 3, 3, 3, 3, 3, 3, 3};
    assert(BlackHole_DoIOOperation(gAudioServerPlugInDriverRef, kObjectID_Device, kObjectID_Stream_Output, 0, kAudioServerPlugInIOOperationWriteMix, 4, &staleCycle, freshIn, NULL) == 0);
    assert(BlackHole_DoIOOperation(gAudioServerPlugInDriverRef, kObjectID_Device, kObjectID_Stream_Input, 0, kAudioServerPlugInIOOperationReadInput, 4, &staleCycle, staleOut, NULL) == 0);
    assert(staleOut[0] == 3 && staleOut[3] == 3);
    free(gRingBuffer);
    gRingBuffer = NULL;
    
    // Zero timestamp catches up all elapsed periods after a stall
    gDevice_HostTicksPerFrame = 1000.0;
    gDevice_AdjustedTicksPerFrame = 1000.0;
    gClockSource_Value = 0;
    gDevice_PreviousTicks = 0;
    gDevice_NumberTimeStamps = 0;
    gDevice_AnchorHostTime = mach_absolute_time() - 5 * kDevice_RingBufferSize * 1000;
    Float64 stampSampleTime = 0;
    UInt64 stampHostTime = 0;
    UInt64 stampSeed = 0;
    assert(BlackHole_GetZeroTimeStamp(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &stampSampleTime, &stampHostTime, &stampSeed) == 0);
    assert(stampSampleTime >= 5 * kDevice_RingBufferSize);
    assert(stampSeed == 1);
    
    return 0;
}
