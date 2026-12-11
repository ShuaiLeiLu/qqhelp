// rea decompile_all
// name: FUN_00629588
// address: 0x629588
// body: available
// range: 0x629588-0x629683 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62959e (push 0x629684 followed by fs-segment stack chaining); handler 0x629684 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00629588(short *param_1)

{
  undefined1 *puVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  puStack_1c = &LAB_00629684;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  iVar3 = (int)*param_1 + (uint)(ushort)param_1[1] + (uint)(ushort)param_1[2];
  iVar4 = iVar3 + (uint)(ushort)param_1[3] + (uint)(ushort)param_1[4] + (uint)(ushort)param_1[5];
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (iVar4 < 1) goto LAB_00629669;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (0 < iVar3) {
    puVar1 = (undefined1 *)((int)register0x00000010 + -4);
    if ((((*param_1 != 0) &&
         (puVar1 = (undefined1 *)((int)register0x00000010 + -4), param_1[1] != 0)) &&
        (puVar1 = (undefined1 *)((int)register0x00000010 + -4), param_1[2] != 0)) &&
       (puVar1 = (undefined1 *)((int)register0x00000010 + -4), (ushort)param_1[1] < 0x20)) {
      uVar2 = FUN_004ad37c(*param_1,CONCAT22((short)((uint)iVar4 >> 0x10),param_1[1]));
      puVar1 = puStack_18;
      if ((ushort)param_1[2] <= uVar2) goto LAB_0062961f;
    }
    puStack_18 = puVar1;
    FUN_004077e0(PTR_LAB_007876c0,&local_8);
    FUN_004124e0(PTR_DAT_0040c0b4,1,local_8);
    FUN_00404c50();
    puVar1 = puStack_18;
  }
LAB_0062961f:
  puStack_18 = puVar1;
  puVar1 = puStack_18;
  if (((uint)(ushort)param_1[3] + (uint)(ushort)param_1[4] + (uint)(ushort)param_1[5] != 0) &&
     (((0x17 < (ushort)param_1[3] || (0x3b < (ushort)param_1[5])) || (0x3b < (ushort)param_1[4]))))
  {
    FUN_004077e0(PTR_LAB_007876c0,&local_c);
    FUN_004124e0(PTR_DAT_0040c0b4,1,local_c);
    FUN_00404c50();
    puVar1 = puStack_18;
  }
LAB_00629669:
  puStack_18 = puVar1;
  puVar1 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0062968b;
  puStack_1c = (undefined1 *)0x629683;
  FUN_00405300(&local_c,2,puVar1);
  return;
}

