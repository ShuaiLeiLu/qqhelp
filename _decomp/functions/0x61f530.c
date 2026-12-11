// rea decompile_all
// name: FUN_0061f530
// address: 0x61f530
// body: available
// range: 0x61f530-0x61f78a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0061f530(int *param_1)

{
  char cVar1;
  short sVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  if (((param_1[0x8e] == 0) || (param_1[0x8f] < 0)) || (param_1[0x90] < 0)) {
    iVar4 = FUN_006202f8(param_1);
    if (iVar4 == 0) {
      if (DAT_00785634 == -1) {
        sVar2 = FUN_0061fb8c(param_1,*(undefined1 *)((int)param_1 + 0x212));
      }
      else {
        sVar2 = FUN_0061fb8c(param_1,(&DAT_00785644)[DAT_00785634]);
      }
      uVar3 = FUN_0056d940(param_1[0x86]);
      cVar1 = FUN_005606c0(uVar3,(int)sVar2);
      if (cVar1 != '\0') {
        FUN_0061fac0(param_1,(int)sVar2);
      }
    }
    else {
      piVar6 = (int *)FUN_006202f8(param_1);
      iVar4 = (**(code **)(*piVar6 + 0x2c))();
      piVar6 = (int *)FUN_006202f8(param_1);
      iVar7 = (**(code **)(*piVar6 + 0x20))();
      if ((char)param_1[0x8b] == '\0') {
        cVar1 = FUN_0056d5dc(param_1[0x86],iVar4 % iVar7);
        if ((cVar1 == '\0') || (cVar1 = FUN_0061fb40(param_1), cVar1 != '\0')) {
          uVar3 = 0;
        }
        else {
          uVar3 = FUN_0043da8c(1,iVar4 / iVar7 + -1);
        }
      }
      else {
        uVar3 = FUN_0043da8c(2,iVar4 / iVar7 + -1);
      }
      piVar6 = (int *)FUN_006202f8(param_1);
      iVar4 = (**(code **)(*piVar6 + 0x2c))();
      if (iVar4 != 0) {
        uVar9 = FUN_006202f8(param_1);
        FUN_0061fd40(param_1,uVar9,uVar3);
      }
    }
  }
  else {
    uVar3 = (**(code **)(*param_1 + 200))();
    iVar4 = FUN_0055a910(uVar3,param_1[0x8f],param_1[0x90]);
    if (-1 < iVar4) {
      FUN_0061f24c(param_1,&uStack_20);
      iVar7 = param_1[0x8e];
      iVar5 = *(int *)(iVar7 + 0x34) / *(int *)(iVar7 + 0x30);
      iVar8 = *(int *)(iVar7 + 0x34) % *(int *)(iVar7 + 0x30);
      if (1 < iVar5) {
        iVar7 = param_1[0x8e];
        iVar8 = *(int *)(iVar7 + 0x34) % *(int *)(iVar7 + 0x30);
        if (iVar8 == 0) {
          uStack_24 = FUN_0043b30c(PTR_LAB_00434d90,1);
          iVar7 = param_1[0x8e];
          cVar1 = FUN_00404544(iVar7,PTR_PTR_004d274c);
          if (cVar1 == '\0') {
            cVar1 = FUN_004678ac(iVar7,iVar4,uStack_24);
          }
          else {
            cVar1 = FUN_004d374c(iVar7,iVar4,uStack_24);
          }
          if (cVar1 == '\0') {
            return;
          }
          if ((char)param_1[0x8b] == '\0') {
            cVar1 = FUN_0056d5dc(param_1[0x86]);
            if ((cVar1 == '\0') || (cVar1 = FUN_0061fb40(param_1), cVar1 != '\0')) {
              uVar3 = 0;
            }
            else {
              uVar3 = FUN_0043da8c(1,iVar5 + -1);
            }
          }
          else {
            uVar3 = FUN_0043da8c(2,iVar5 + -1);
          }
          FUN_0061fd40(param_1,uStack_24,uVar3);
          FUN_00414340(&uStack_24);
          return;
        }
      }
      uVar9 = 1;
      uVar3 = FUN_0043b8dc(*(undefined4 *)(param_1[0x86] + 0x4c),iVar8,iVar7,1,iVar4,uStack_1c);
      FUN_00467e90(param_1[0x8e],uVar3,uStack_20,uVar9,iVar4,uStack_1c);
    }
  }
  return;
}

