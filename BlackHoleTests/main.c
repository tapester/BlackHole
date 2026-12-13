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
    
    data = calloc(size, 1);
    BlackHole_GetPropertyData(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, size, &size, data);
    assert(data[0] == 0);
    free(data);
    
    address.mScope = kAudioObjectPropertyScopeOutput;
    BlackHole_GetPropertyDataSize(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, &size);
    assert(size == 16);
    
    data = calloc(size, 1);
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
    
    data = calloc(size, 1);
    BlackHole_GetPropertyData(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, size, &size, data);
    assert(data[0] == 0);
    free(data);
    
    address.mScope = kAudioObjectPropertyScopeOutput;
    BlackHole_GetPropertyDataSize(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, &size);
    assert(size == 4);
    
    data = calloc(size, 1);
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
    
    data = calloc(size, 1);
    BlackHole_GetPropertyData(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, size, &size, data);
    assert(data[0] == 0);
    free(data);
    
    address.mScope = kAudioObjectPropertyScopeOutput;
    BlackHole_GetPropertyDataSize(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, &size);
    assert(size == 8);
    
    data = calloc(size, 1);
    BlackHole_GetPropertyData(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, size, &size, data);
    assert(data[0] == 8);
    assert(data[1] == 9);
    free(data);

    

    
    // Control list with pitch hidden (default): clock source is the third control
    address.mSelector = kAudioClockDevicePropertyControlList;
    address.mScope = kAudioObjectPropertyScopeGlobal;
    BlackHole_GetPropertyDataSize(gAudioServerPlugInDriverRef, kObjectID_Device, 0, &address, 0, NULL, &size);
    assert(size == 12);
    data = calloc(size, 1);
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
    free(gRingBuffer);
    gRingBuffer = NULL;
    
    return 0;
}
