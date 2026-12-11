// rea decompile_all
// name: FUN_0054839c
// address: 0x54839c
// body: available
// range: 0x54839c-0x548644 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5483b9 (push 0x548645 followed by fs-segment stack chaining); handler 0x548645 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0054839c(int param_1,int param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_20 = &LAB_00548645;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if ((char)PTR_LAB_00408cff_1_0077aec4 == '\0') {
    iVar3 = FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x14) + 0xc0));
    puVar1 = puStack_1c;
    if ((*(byte *)(iVar3 + 0x75) & 4) != 0) {
      PTR_LAB_00408cff_1_0077aec4._0_1_ = 1;
      if (param_2 == 0) {
        param_2 = *(int *)(*(int *)(param_1 + 0x14) + 0x264);
      }
      if (param_2 != 0) {
        FUN_00548bb0(param_1);
        local_c = FUN_004328ec(param_2);
        if (-1 < local_c + -1) {
          iVar3 = 0;
          do {
            uVar4 = FUN_004328c0(param_2,iVar3);
            cVar2 = FUN_00548740(param_1,uVar4);
            if (cVar2 != '\0') {
              uVar4 = FUN_004328c0(param_2,iVar3);
              cVar2 = FUN_00404544(uVar4,PTR_LAB_00455f20);
              if (cVar2 == '\0') {
                uVar4 = FUN_004328c0(param_2,iVar3);
                cVar2 = FUN_00404544(uVar4,PTR_PTR_00443810);
                if (cVar2 != '\0') {
                  uVar4 = FUN_004328c0(param_2,iVar3);
                  cVar2 = FUN_00404544(uVar4,PTR_PTR_00569bcc);
                  if (cVar2 == '\0') {
                    uVar4 = FUN_004328c0(param_2,iVar3);
                    FUN_0053f2e4(*(undefined4 *)(param_1 + 0x14),uVar4,1);
                  }
                }
              }
              else {
                FUN_004052dc(&local_8);
                uVar4 = FUN_004328c0(param_2,iVar3);
                FUN_00547e34(param_1,uVar4,local_8);
              }
            }
            uVar4 = FUN_004328c0(param_2,iVar3);
            cVar2 = FUN_00404544(uVar4,PTR_LAB_00455f20);
            if (cVar2 != '\0') {
              FUN_004328c0(param_2,iVar3);
              cVar2 = FUN_00460e20();
              if ((cVar2 != '\0') &&
                 (iVar5 = FUN_004328c0(param_2,iVar3), *(int *)(iVar5 + 0x30) != 0)) {
                PTR_LAB_00408cff_1_0077aec4._0_1_ = 0;
                uVar4 = FUN_004328c0(param_2,iVar3);
                FUN_0054839c(param_1,uVar4);
              }
            }
            iVar3 = iVar3 + 1;
            local_c = local_c + -1;
          } while (local_c != 0);
        }
        local_c = FUN_0045d814(param_2);
        if (-1 < local_c + -1) {
          iVar3 = 0;
          do {
            uVar4 = FUN_0045d7d8(param_2,iVar3);
            cVar2 = FUN_00548740(param_1,uVar4);
            if (cVar2 != '\0') {
              uVar4 = FUN_0045d7d8(param_2,iVar3);
              cVar2 = FUN_00404544(uVar4,PTR_LAB_00455f20);
              if (cVar2 == '\0') {
                uVar4 = FUN_0045d7d8(param_2,iVar3);
                cVar2 = FUN_00404544(uVar4,PTR_PTR_00443954);
                if (cVar2 == '\0') {
                  uVar4 = FUN_0045d7d8(param_2,iVar3);
                  cVar2 = FUN_00404544(uVar4,PTR_PTR_0048344c);
                  if (cVar2 != '\0') {
                    uVar4 = FUN_0045d7d8(param_2,iVar3);
                    FUN_00548130(param_1,uVar4);
                  }
                }
                else {
                  uVar4 = FUN_0045d7d8(param_2,iVar3);
                  FUN_0053f2e4(*(undefined4 *)(param_1 + 0x14),uVar4,1);
                }
              }
              else {
                FUN_004052dc(&local_8);
                uVar4 = FUN_0045d7d8(param_2,iVar3);
                FUN_00547e34(param_1,uVar4,local_8);
              }
            }
            uVar4 = FUN_0045d7d8(param_2,iVar3);
            cVar2 = FUN_00404544(uVar4,PTR_LAB_00455f20);
            if (cVar2 != '\0') {
              FUN_0045d7d8(param_2,iVar3);
              cVar2 = FUN_00460e20();
              if ((cVar2 != '\0') &&
                 (iVar5 = FUN_0045d7d8(param_2,iVar3), *(int *)(iVar5 + 0x30) != 0)) {
                PTR_LAB_00408cff_1_0077aec4._0_1_ = 0;
                uVar4 = FUN_0045d7d8(param_2,iVar3);
                FUN_0054839c(param_1,uVar4);
              }
            }
            iVar3 = iVar3 + 1;
            local_c = local_c + -1;
          } while (local_c != 0);
        }
      }
      PTR_LAB_00408cff_1_0077aec4._0_1_ = '\0';
      puVar1 = puStack_1c;
    }
  }
  puStack_1c = puVar1;
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0054864c;
  puStack_20 = (undefined1 *)0x548644;
  FUN_004052dc(&local_8,uStack_24,puVar1);
  return;
}

