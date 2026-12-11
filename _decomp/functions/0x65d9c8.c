// rea decompile_all
// name: FUN_0065d9c8
// address: 0x65d9c8
// body: available
// range: 0x65d9c8-0x65dac7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0065d9c8(int *param_1,undefined4 param_2)

{
  char cVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  
  if ((char)param_1[0x92] == '\0') {
    iVar3 = 0;
  }
  else if ((char)param_1[0x92] == '\x01') {
    iVar4 = FUN_0065e0b4(param_1);
    iVar3 = param_1[0x13] - iVar4 >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((param_1[0x13] - iVar4 & 1U) != 0);
    }
  }
  else {
    iVar3 = FUN_0065e0b4(param_1);
    iVar3 = param_1[0x13] - iVar3;
  }
  iVar4 = (**(code **)(*(int *)param_1[0x89] + 0x2c))();
  if (iVar4 < 1) {
    uVar6 = (**(code **)(*param_1 + 200))();
    sVar2 = FUN_0065e0d8(param_1,uVar6);
    uVar6 = FUN_0056d940(param_1[0x86]);
    cVar1 = FUN_005606c0(uVar6,(int)sVar2);
    if (cVar1 == '\0') {
      FUN_00407b64(0,0,0x10,param_2,0x10);
    }
    else {
      FUN_0065e740(param_1,(int)sVar2,param_2);
    }
  }
  else {
    cVar1 = FUN_004045b4(param_1);
    if (cVar1 == '\x01') {
      iVar4 = FUN_0065e0b4(param_1);
      iVar4 = iVar4 + iVar3;
      iVar5 = FUN_0065e184(param_1);
      FUN_00407b64(param_1[0x8c],iVar3,iVar5 + param_1[0x8c],param_2,iVar4);
    }
    else {
      iVar4 = FUN_0065e0b4(param_1);
      iVar4 = iVar4 + iVar3;
      iVar5 = FUN_0065e184(param_1);
      FUN_00407b64((param_1[0x12] - iVar5) - param_1[0x8c],iVar3,param_1[0x12] - param_1[0x8c],
                   param_2,iVar4);
    }
  }
  return;
}

