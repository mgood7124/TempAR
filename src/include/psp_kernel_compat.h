/*
 * Compatibility forward declaration for PSPSDK revisions whose pspkernel.h
 * includes pspmodulemgr_kernel.h before the LoadCore structure definition.
 * The module manager only stores a pointer to this type in its declarations.
 */
#ifndef TEMPAR_PSP_KERNEL_COMPAT_H
#define TEMPAR_PSP_KERNEL_COMPAT_H

typedef struct SceLoadCoreExecFileInfo SceLoadCoreExecFileInfo;

#endif
