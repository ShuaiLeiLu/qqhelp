// rea decompile_all
// name: FUN_005917ec
// address: 0x5917ec
// body: available
// range: 0x5917ec-0x59198c inclusive
// range: 0x591994-0x59199a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5918a3 (push 0x59198d followed by fs-segment stack chaining); handler 0x59198d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005917ec(undefined4 param_1,undefined4 param_2)

{
  byte bVar1;
  bool bVar2;
  undefined1 *puVar3;
  int iVar4;
  int *piVar5;
  undefined4 uVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  byte *local_c;
  undefined1 local_8 [4];
  
  puStack_24 = (undefined1 *)0x591802;
  FUN_004052dc(param_2);
  puStack_24 = (undefined1 *)0x591809;
  iVar4 = FUN_0040559c(param_1);
  if (iVar4 != 0) {
    bVar2 = false;
    puStack_24 = (undefined1 *)0x59181e;
    local_c = (byte *)FUN_0040579c(param_1);
    if (-1 < iVar4 + -1) {
      iVar7 = iVar4;
      do {
        bVar1 = *local_c;
        if (bVar1 < 0x28) {
          if (bVar1 == 0x27) {
            bVar2 = true;
          }
          else if (bVar1 == 0x22) {
            bVar2 = true;
          }
          else if (bVar1 == 0x26) {
            bVar2 = true;
          }
        }
        else if (bVar1 == 0x3c) {
          bVar2 = true;
        }
        else if (bVar1 == 0x3e) {
          bVar2 = true;
        }
        local_c = local_c + 1;
        iVar7 = iVar7 + -1;
      } while (iVar7 != 0);
    }
    if (bVar2) {
      puStack_24 = (undefined1 *)0x591895;
      piVar5 = (int *)FUN_0058508c(PTR_PTR_00584ee8,1,iVar4 * 2);
      puStack_28 = &LAB_0059198d;
      uStack_2c = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_2c;
      puStack_24 = local_8 + 4;
      local_c = (byte *)FUN_0040579c(param_1);
      if (-1 < iVar4 + -1) {
        do {
          bVar1 = *local_c;
          if (bVar1 < 0x28) {
            if (bVar1 == 0x27) {
              (**(code **)(*piVar5 + 0x10))(piVar5,s__apos__005919b4,6);
            }
            else if (bVar1 == 0x22) {
              (**(code **)(*piVar5 + 0x10))(piVar5,s__quot__005919a4,6);
            }
            else {
              if (bVar1 != 0x26) goto LAB_00591945;
              (**(code **)(*piVar5 + 0x10))(piVar5,s__amp__005919c4,5);
            }
          }
          else if (bVar1 == 0x3c) {
            (**(code **)(*piVar5 + 0x10))(piVar5,&DAT_005919d4,4);
          }
          else if (bVar1 == 0x3e) {
            (**(code **)(*piVar5 + 0x10))(piVar5,&DAT_005919e4,4);
          }
          else {
LAB_00591945:
            (**(code **)(*piVar5 + 0x10))(piVar5,local_c,1);
          }
          local_c = local_c + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
      uVar6 = FUN_0042bac8(piVar5);
      FUN_004053cc(param_2,piVar5[1],uVar6);
      puVar3 = puStack_24;
      *in_FS_OFFSET = uStack_2c;
      puStack_24 = (undefined1 *)0x591994;
      puStack_28 = (undefined1 *)0x59198c;
      FUN_004043ac(piVar5,uStack_2c,puVar3);
      return;
    }
    puStack_24 = (undefined1 *)0x591880;
    FUN_00405330(param_2,param_1);
  }
  return;
}

