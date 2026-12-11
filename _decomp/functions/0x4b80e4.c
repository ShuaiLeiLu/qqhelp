// rea decompile_all
// name: FUN_004b80e4
// address: 0x4b80e4
// body: available
// range: 0x4b80e4-0x4b82a9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4b810d (push 0x4b82aa followed by fs-segment stack chaining); handler 0x4b82aa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004b80e4(int param_1,undefined4 param_2,undefined1 param_3,int *param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined1 local_5;
  
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  puStack_40 = &LAB_004b82aa;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  local_c = 0;
  local_5 = param_3;
  FUN_00405330(param_4,param_2);
  iVar3 = FUN_0040559c(param_1);
  if (0 < iVar3) {
    local_18 = 1;
    local_1c = iVar3;
    do {
      cVar2 = FUN_004b7958(param_1,local_18);
      if ((byte)(cVar2 - 1U) < 2) {
        local_14 = FUN_004b7e74(param_1,local_18);
        local_10 = FUN_0040559c(*param_4);
        local_10 = local_10 + 1;
        iVar5 = local_c + 1;
        iVar3 = FUN_0040559c(*param_4);
        if (iVar5 <= iVar3) {
          local_20 = (iVar3 - iVar5) + 1;
          do {
            cVar2 = FUN_004b7b28(*(undefined1 *)(param_1 + -1 + local_18));
            if (cVar2 == *(char *)(*param_4 + -1 + iVar5)) {
              local_10 = iVar5;
              break;
            }
            iVar5 = iVar5 + 1;
            local_20 = local_20 + -1;
          } while (local_20 != 0);
        }
        iVar3 = FUN_0040559c(*param_4);
        if (iVar3 < local_10) {
          uVar4 = FUN_004b7b28(*(undefined1 *)(param_1 + -1 + local_18));
          FUN_004054c4(&local_24,uVar4);
          FUN_004055a4(param_4,local_24);
        }
        iVar3 = local_14 - (local_c + 1);
        FUN_004b7f4c(param_1,*param_4,local_c + 1,&local_28,
                     CONCAT31((int3)((uint)iVar3 >> 8),local_5),iVar3,local_10);
        FUN_00405330(param_4,local_28);
        local_c = local_14;
      }
      local_18 = local_18 + 1;
      local_1c = local_1c + -1;
    } while (local_1c != 0);
  }
  uVar4 = FUN_0040559c(param_1);
  iVar3 = FUN_004b7e74(param_1,uVar4);
  iVar5 = FUN_0040559c(*param_4);
  if (iVar3 != iVar5) {
    iVar5 = FUN_0040559c(*param_4);
    FUN_004b7f4c(param_1,*param_4,local_c + 1,&local_2c,
                 CONCAT31((int3)((uint)(iVar5 + 1) >> 8),local_5),iVar3 - local_c,iVar5 + 1);
    FUN_00405330(param_4,local_2c);
  }
  iVar3 = FUN_0040559c(*param_4);
  if (0 < iVar3) {
    local_14 = 1;
    local_1c = iVar3;
    do {
      if (*(char *)(*param_4 + -1 + local_14) == ' ') {
        cVar2 = FUN_004b7f24(param_1,local_14 + -1);
        if (cVar2 == '\0') {
          iVar3 = thunk_FUN_004057a8(param_4);
          *(undefined1 *)(iVar3 + -1 + local_14) = local_5;
        }
      }
      local_14 = local_14 + 1;
      local_1c = local_1c + -1;
    } while (local_1c != 0);
  }
  puVar1 = puStack_3c;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_004b82b1;
  puStack_40 = (undefined1 *)0x4b82a9;
  FUN_00405300(&local_2c,3,puVar1);
  return;
}

