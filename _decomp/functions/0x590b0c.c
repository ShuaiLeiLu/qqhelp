// rea decompile_all
// name: FUN_00590b0c
// address: 0x590b0c
// body: available
// range: 0x590b0c-0x590d6b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x590b35 (push 0x590d6c followed by fs-segment stack chaining); handler 0x590d6c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00590b0c(int *param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  char *pcVar2;
  undefined *puVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar5;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined *local_28;
  undefined1 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  char local_15;
  char local_14 [8];
  int local_c;
  undefined4 local_8;
  
  puStack_40 = local_14 + 0x10;
  local_38 = 0;
  local_34 = 0;
  local_2c = 0;
  local_30 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_44 = &LAB_00590d6c;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  local_8 = param_1;
  if (param_1[0xc] < 5) {
    puVar5 = &local_1c;
    puStack_40 = local_14 + 0x10;
    FUN_004077e0(&PTR_DAT_00588fd4,&local_20,param_3,puVar5);
    local_28 = (undefined *)local_8[0xc];
    local_24 = 0;
    FUN_0040e878(local_20,&local_28,0,puVar5);
    (**(code **)(*local_8 + 0xc))(local_8,local_8,2,local_1c);
  }
  else {
    FUN_00403188(param_1[7],local_14,4);
    local_c = 0;
    do {
      local_15 = '\x01';
      iVar4 = *(int *)(&DAT_0077f2c0 + local_c * 10);
      if (-1 < iVar4 + -1) {
        pcVar2 = local_14;
        puVar3 = &DAT_0077f2bc;
        do {
          if (puVar3[local_c * 10] != *pcVar2) {
            local_15 = '\0';
            break;
          }
          puVar3 = puVar3 + 1;
          pcVar2 = pcVar2 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
      if (local_15 != '\0') {
        local_8[2] = *(int *)(&DAT_0077f2bc + local_c * 10);
        local_8[3] = *(int *)(&DAT_0077f2c0 + local_c * 10);
        *(undefined2 *)(local_8 + 4) = *(undefined2 *)(&DAT_0077f2c4 + local_c * 10);
        *(char *)(local_8 + 9) = (char)local_8[4];
        break;
      }
      local_c = local_c + 1;
    } while (local_c < 0xf);
    if (local_15 == '\0') {
      FUN_004077e0(&PTR_DAT_00588fdc,&local_38);
      (**(code **)(*local_8 + 0xc))(local_8,local_8,2,local_38);
      *(undefined1 *)(local_8 + 9) = 1;
    }
    else {
      if (3 < *(byte *)(local_8 + 9)) {
        puVar5 = &local_2c;
        FUN_004077e0(&PTR_DAT_00588fe4,&local_30);
        local_28 = (&PTR_DAT_0077f178)[*(byte *)(local_8 + 9)];
        local_24 = 0xb;
        FUN_0040e878(local_30,&local_28,0,puVar5);
        (**(code **)(*local_8 + 0xc))(local_8,local_8,3,local_2c);
        goto LAB_00590d44;
      }
      if (*(char *)((int)local_8 + 0x11) != '\0') {
        local_8[0xc] = local_8[6] - local_8[3];
        FUN_00403188(local_8[7] + local_8[3],local_8[7],local_8[6] - local_8[3]);
        FUN_00406a34(local_8 + 7,PTR_DAT_00586014,1,local_8[0xc]);
        local_28 = (&PTR_DAT_0077f178)[*(byte *)(local_8 + 9)];
        local_24 = 0xb;
        FUN_0040e878(s_BOM_with_encoding__s_00590d80,&local_28,0,&local_34);
        (**(code **)(*local_8 + 0xc))(local_8,local_8,0,local_34);
      }
    }
    FUN_0059064c(local_8);
  }
LAB_00590d44:
  puVar1 = puStack_40;
  *in_FS_OFFSET = uStack_48;
  puStack_40 = &LAB_00590d73;
  puStack_44 = (undefined1 *)0x590d5e;
  FUN_00405300(&local_38,4,puVar1);
  puStack_44 = (undefined1 *)0x590d6b;
  FUN_00405300(&local_20,2);
  return;
}

