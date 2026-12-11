// rea decompile_all
// name: FUN_004c7cf8
// address: 0x4c7cf8
// body: available
// range: 0x4c7cf8-0x4c7f68 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_004c7cf8(int param_1,int *param_2,int *param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined1 local_30 [8];
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  undefined1 local_11;
  int *local_10;
  byte local_b;
  char local_a;
  byte local_9;
  int *local_8;
  
  local_11 = 0;
  *(undefined1 *)(param_1 + 0x22c) = *(undefined1 *)(DAT_0078cb30 + 0x40);
  local_10 = param_3;
  local_8 = param_2;
  FUN_004c8524(param_1,&local_28);
  local_8[2] = local_8[2] - local_20;
  FUN_004c8524(param_1,&local_28);
  local_8[3] = local_8[3] - local_1c;
  FUN_004c8524(param_1,&local_28);
  *local_8 = *local_8 + local_28;
  FUN_004c8524(param_1,&local_28);
  local_8[1] = local_8[1] + local_24;
  local_18 = FUN_0055aa54(local_8,0);
  iVar2 = FUN_0055aa68(local_8,0);
  if ((*(char *)(param_1 + 0x22c) == '\x01') || (*(char *)(param_1 + 0x22c) == '\x03')) {
    local_b = 1;
  }
  else {
    local_b = 0;
  }
  local_b = local_b ^ 1;
  local_9 = 1 < (byte)(*(char *)(param_1 + 0x22c) - 2U);
  if (local_b == 0) {
    FUN_00407c24(local_8,0,-iVar2);
  }
  if (local_9 == 0) {
    FUN_00407c24(local_8,-local_18,0);
  }
  local_a = '\0';
  FUN_00407b80(*local_8,local_8[1],local_30);
  iVar3 = FUN_004791fc(*(undefined4 *)PTR_DAT_007876e4,local_30,0);
  if (iVar3 != 0) {
    iVar4 = FUN_00477fd4(iVar3);
    iVar5 = FUN_00477fb8(iVar3);
    if (iVar4 + iVar5 < local_8[3]) {
      cVar1 = FUN_004c668c(DAT_0078cb30);
      if (cVar1 == '\0') {
        FUN_004c7cdc(local_10[1] - iVar2,0);
      }
      else {
        iVar4 = FUN_00477fd4(iVar3);
        iVar5 = FUN_00477fb8(iVar3);
        FUN_004c7cdc((iVar4 + iVar5) - iVar2,0);
      }
    }
    iVar2 = FUN_00477fd4(iVar3);
    if (local_8[1] < iVar2) {
      uVar6 = FUN_00477fd4(iVar3);
      FUN_004c7cdc(uVar6,1);
    }
    iVar2 = FUN_00477fa0(iVar3);
    iVar4 = FUN_00477fec(iVar3);
    if (iVar2 + iVar4 < local_8[2]) {
      cVar1 = FUN_004c668c(DAT_0078cb30);
      if (cVar1 == '\0') {
        FUN_004c7cc0(*local_10 - local_18,0);
      }
      else {
        iVar2 = FUN_00477fa0(iVar3);
        iVar4 = FUN_00477fec(iVar3);
        FUN_004c7cc0((iVar2 + iVar4) - local_18,0);
      }
    }
    iVar2 = FUN_00477fa0(iVar3);
    if (*local_8 < iVar2) {
      uVar6 = FUN_00477fa0(iVar3);
      FUN_004c7cc0(uVar6,1);
    }
    if (local_a != '\0') {
      local_11 = *(undefined1 *)((uint)local_b * 2 + 0x77ada0 + (uint)local_9);
    }
    FUN_004c8524(param_1,&local_28);
    local_8[2] = local_8[2] + local_20;
    FUN_004c8524(param_1,&local_28);
    local_8[3] = local_8[3] + local_1c;
    FUN_004c8524(param_1,&local_28);
    *local_8 = *local_8 - local_28;
    FUN_004c8524(param_1,&local_28);
    local_8[1] = local_8[1] - local_24;
  }
  return local_11;
}

