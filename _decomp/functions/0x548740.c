// rea decompile_all
// name: FUN_00548740
// address: 0x548740
// body: available
// range: 0x548740-0x548a36 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x548771 (push 0x548a37 followed by fs-segment stack chaining); handler 0x548a37 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00548740(int param_1,undefined4 *param_2)

{
  int *piVar1;
  undefined4 uVar2;
  undefined1 *puVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar8;
  undefined4 uStack_140;
  undefined1 *puStack_13c;
  undefined1 *puStack_138;
  undefined4 local_128;
  undefined4 local_124;
  undefined1 local_120 [256];
  undefined4 local_20;
  undefined4 local_1c;
  int local_18;
  int local_14;
  undefined1 local_d;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_138 = local_120 + 0x11c;
  local_124 = 0;
  local_128 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_13c = &LAB_00548a37;
  uStack_140 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_140;
  local_d = 0;
  puVar3 = local_120 + 0x11c;
  local_c = param_2;
  local_8 = param_1;
  if ((((param_2[3] & 0x100) != 0x100) &&
      ((cVar4 = FUN_00404544(param_2,PTR_LAB_00455f20), cVar4 == '\0' ||
       (cVar4 = FUN_00530f7c(local_c), puVar3 = puStack_138, cVar4 != '\0')))) &&
     ((cVar4 = FUN_00404544(local_c,PTR_LAB_00455f20), cVar4 == '\0' ||
      (cVar4 = FUN_0051ca70(local_c,7), puVar3 = puStack_138, cVar4 == '\0')))) {
    cVar4 = FUN_00404544(local_c,PTR_PTR_004562fc);
    if (cVar4 == '\0') {
      cVar4 = FUN_00404544(local_c,DAT_007750d8);
      if (cVar4 == '\0') {
        cVar4 = FUN_00404544(local_c,PTR_PTR_004701fc);
        if (cVar4 == '\0') {
          iVar5 = FUN_0056d940(*(undefined4 *)(*(int *)(local_8 + 0x14) + 0xc0));
          iVar5 = FUN_00406858(*(undefined4 *)(iVar5 + 0x7aac));
          puVar3 = puStack_138;
          if (-1 < iVar5 + -1) {
            local_14 = 0;
            local_18 = iVar5;
            do {
              iVar5 = FUN_0056d940(*(undefined4 *)(*(int *)(local_8 + 0x14) + 0xc0));
              iVar5 = (**(code **)(**(int **)(*(int *)(iVar5 + 0x7aac) + local_14 * 4) + 0x14))();
              if (-1 < iVar5 + -1) {
                iVar7 = 0;
                uVar8 = true;
                do {
                  iVar6 = FUN_0056d940(*(undefined4 *)(*(int *)(local_8 + 0x14) + 0xc0));
                  piVar1 = *(int **)(*(int *)(iVar6 + 0x7aac) + local_14 * 4);
                  (**(code **)(*piVar1 + 0xc))(piVar1,iVar7,&local_1c);
                  uVar2 = local_1c;
                  FUN_004042fc(*local_c,local_120);
                  FUN_00405540(&local_20,local_120);
                  FUN_004056e8(uVar2,local_20);
                  if ((bool)uVar8) {
                    local_d = 1;
                    puVar3 = puStack_138;
                    goto LAB_00548a0c;
                  }
                  iVar7 = iVar7 + 1;
                  iVar5 = iVar5 + -1;
                  uVar8 = iVar5 == 0;
                } while (!(bool)uVar8);
              }
              local_14 = local_14 + 1;
              local_18 = local_18 + -1;
              puVar3 = puStack_138;
            } while (local_18 != 0);
          }
        }
        else {
          local_d = FUN_00548688();
          puVar3 = puStack_138;
        }
      }
      else {
        local_d = FUN_00548688();
        puVar3 = puStack_138;
      }
    }
    else {
      cVar4 = FUN_00404544(local_c,PTR_PTR_00443810);
      if (cVar4 == '\0') {
        cVar4 = FUN_00404544(local_c,PTR_PTR_0048344c);
        puVar3 = puStack_138;
        if (cVar4 != '\0') {
          iVar5 = FUN_0056d940(*(undefined4 *)(*(int *)(local_8 + 0x14) + 0xc0));
          iVar5 = FUN_00406858(*(undefined4 *)(iVar5 + 0x7aac));
          puVar3 = puStack_138;
          if (-1 < iVar5 + -1) {
            local_14 = 0;
            local_18 = iVar5;
            do {
              iVar5 = FUN_0056d940(*(undefined4 *)(*(int *)(local_8 + 0x14) + 0xc0));
              iVar5 = (**(code **)(**(int **)(*(int *)(iVar5 + 0x7aac) + local_14 * 4) + 0x14))();
              if (-1 < iVar5 + -1) {
                iVar7 = 0;
                uVar8 = true;
                do {
                  iVar6 = FUN_0056d940(*(undefined4 *)(*(int *)(local_8 + 0x14) + 0xc0));
                  piVar1 = *(int **)(*(int *)(iVar6 + 0x7aac) + local_14 * 4);
                  (**(code **)(*piVar1 + 0xc))(piVar1,iVar7,&local_124);
                  uVar2 = local_124;
                  FUN_004042fc(*local_c,local_120);
                  FUN_00405540(&local_128,local_120);
                  FUN_004056e8(uVar2,local_128);
                  if ((bool)uVar8) {
                    local_d = FUN_00548688();
                    puVar3 = puStack_138;
                    goto LAB_00548a0c;
                  }
                  iVar7 = iVar7 + 1;
                  iVar5 = iVar5 + -1;
                  uVar8 = iVar5 == 0;
                } while (!(bool)uVar8);
              }
              local_14 = local_14 + 1;
              local_18 = local_18 + -1;
              puVar3 = puStack_138;
            } while (local_18 != 0);
          }
        }
      }
      else {
        local_d = FUN_00548688();
        puVar3 = puStack_138;
      }
    }
  }
LAB_00548a0c:
  puStack_138 = puVar3;
  puVar3 = puStack_138;
  *in_FS_OFFSET = uStack_140;
  puStack_138 = &LAB_00548a3e;
  puStack_13c = (undefined1 *)0x548a29;
  FUN_00405300(&local_128,2,puVar3);
  puStack_13c = (undefined1 *)0x548a36;
  FUN_00405300(&local_20,2);
  return;
}

