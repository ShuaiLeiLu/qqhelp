// rea decompile_all
// name: FUN_0063fd04
// address: 0x63fd04
// body: available
// range: 0x63fd04-0x63fe73 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x63fd2c (push 0x63fe74 followed by fs-segment stack chaining); handler 0x63fe74 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0063fd04(undefined4 param_1,int *param_2,int param_3)

{
  char cVar1;
  undefined1 *puVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 local_18;
  undefined *local_14;
  undefined1 local_10;
  undefined *local_c;
  undefined1 local_8;
  undefined1 auStack_7 [3];
  
  puStack_3c = auStack_7 + 3;
  local_28 = 0;
  local_2c = 0;
  local_20 = 0;
  local_24 = 0;
  puStack_40 = &LAB_0063fe74;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puVar2 = auStack_7 + 3;
  if ((&DAT_00785a08)[*(byte *)(param_2 + 0x10)] != (&DAT_00785a08)[*(byte *)(param_3 + 0x21)]) {
    FUN_00636704(param_2,&local_20);
    local_1c = local_20;
    local_18 = 0xb;
    local_14 = (&PTR_s_Unknown_007858a8)[*(byte *)(param_2 + 0x10)];
    local_10 = 0xb;
    local_c = (&PTR_s_Unknown_007858a8)[*(byte *)(param_3 + 0x21)];
    local_8 = 0xb;
    FUN_004077e0(PTR_PTR_00786f0c,&local_24);
    FUN_006341e0(local_24,&local_1c,2);
    uStack_48 = param_1;
    puVar2 = puStack_3c;
  }
  puStack_3c = puVar2;
  cVar1 = (char)param_2[0x10];
  if (((cVar1 == '\b') || ((byte)(cVar1 - 0xcU) < 2)) || (cVar1 == '\x1c')) {
    iVar3 = (**(code **)(*param_2 + 0x88))();
    iVar4 = FUN_00634bc4(param_3);
    if (iVar3 != iVar4) {
      FUN_00636704(param_2,&local_28);
      local_1c = local_28;
      local_18 = 0xb;
      local_14 = (undefined *)(**(code **)(*param_2 + 0x88))();
      local_10 = 0;
      local_c = (undefined *)FUN_00634bc4(param_3);
      local_8 = 0;
      FUN_004077e0(PTR_PTR_00787164,&local_2c);
      FUN_006341e0(local_2c,&local_1c,2);
    }
  }
  if (((char)param_2[0x10] == '\x01') || ((byte)((char)param_2[0x10] - 0x17U) < 2)) {
    iVar3 = (**(code **)(*param_2 + 0x88))();
    iVar4 = FUN_00634bc4(param_3);
    if ((iVar4 < iVar3) && (*(char *)((int)param_2 + 0x41) == '\0')) {
      uVar5 = FUN_00634bc4(param_3);
      (**(code **)(*param_2 + 0xc4))(param_2,uVar5);
    }
  }
  puVar2 = puStack_40;
  *in_FS_OFFSET = uStack_48;
  puStack_40 = &LAB_0063fe7b;
  uStack_44 = 0x63fe73;
  FUN_00405300(&local_2c,4,puVar2);
  return;
}

