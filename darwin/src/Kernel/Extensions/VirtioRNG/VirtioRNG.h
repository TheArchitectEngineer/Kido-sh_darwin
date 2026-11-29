/*
 * Copyright (c) 2026 The kido authors
 * SPDX-License-Identifier: Apache-2.0
 */
#pragma once

#include <IOKit/IOService.h>
#include <IOKit/IOLocks.h>
#include <IOKit/IOWorkLoop.h>
#include <IOKit/IOInterruptEventSource.h>
#include <IOKit/IOBufferMemoryDescriptor.h>
#include <IOKit/pci/IOPCIDevice.h>
#include "IOVirtIOTransport.h"

class VirtioRNG : public IOService {
    OSDeclareDefaultStructors(VirtioRNG)

public:
    bool start(IOService *provider) override;
    void stop(IOService *provider) override;
    void free() override;

private:
    bool setupQueue();
    bool setupBuffer();
    bool setupInterrupt();
    bool armRequestLocked();
    void drainAndRearmLocked();
    void consumeEntropyLocked(uint32_t usedLen);
    void interruptOccurred(IOInterruptEventSource *source, int count);

    IOPCIDevice *fPCIDevice;
    IOVirtIOTransport fTransport;
    VirtQueue fQueue;
    IOBufferMemoryDescriptor *fEntropyMem;
    uint8_t *fEntropyBuf;
    uint64_t fEntropyPhys;

    IOLock *fLock;
    IOWorkLoop *fWorkLoop;
    IOInterruptEventSource *fInterruptSource;

    uint64_t fReseedCount;
    uint64_t fTotalBytes;
    uint16_t fArmedHead;
    bool fArmed;
    bool fUseInterrupts;
    bool fPCIOpen;
    bool fTransportAttached;
    bool fDead;
};
