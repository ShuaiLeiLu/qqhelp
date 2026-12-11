// rea decompile_all
// name: FUN_0062204c
// address: 0x62204c
// body: available
// range: 0x62204c-0x622165 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x622064 (push 0x622166 followed by fs-segment stack chaining); handler 0x622166 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062204c(int param_1)

{
  undefined1 *puVar1;
  LPVOID *ppvVar2;
  undefined4 uVar3;
  HRESULT HVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar5;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (int *)0x0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  puStack_20 = &LAB_00622166;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_8 = param_1;
  if (((*(byte *)(param_1 + 0x1c) & 0x10) == 0) && (*(int *)(*(int *)(param_1 + 0x208) + 0x28) != 0)
     ) {
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    ppvVar2 = (LPVOID *)FUN_00407300(&local_c);
    CoGetClassObject(*(IID **)(local_8 + 0x208),5,(LPVOID)0x0,(IID *)&DAT_00622174,ppvVar2);
    FUN_004b3354();
    FUN_00405b38(&local_10,*(undefined4 *)(*(int *)(local_8 + 0x208) + 0x28));
    FUN_004077e0(PTR_PTR_007865d0,&local_14);
    uVar5 = local_14;
    FUN_00407300(local_8 + 0x218);
    uVar3 = (**(code **)(*local_c + 0x1c))();
    FUN_00621ff4(uVar3,uVar5);
  }
  else {
    FUN_004077e0(PTR_LAB_00787420,&local_18,0,(int)register0x00000010 + -4);
    uVar5 = local_18;
    ppvVar2 = (LPVOID *)FUN_00407300(local_8 + 0x218);
    HVar4 = CoCreateInstance(*(IID **)(local_8 + 0x208),(LPUNKNOWN)0x0,5,(IID *)&DAT_00622184,
                             ppvVar2);
    FUN_00621ff4(HVar4,uVar5);
  }
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0062216d;
  puStack_20 = (undefined1 *)0x622155;
  FUN_00405300(&local_18,2,puVar1);
  puStack_20 = (undefined1 *)0x62215d;
  FUN_004059e8(&local_10);
  puStack_20 = (undefined1 *)0x622165;
  FUN_00407300(&local_c);
  return;
}

