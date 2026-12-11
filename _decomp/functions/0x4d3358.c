// rea decompile_all
// name: FUN_004d3358
// address: 0x4d3358
// body: available
// range: 0x4d3358-0x4d363d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d3358(int param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  HIMAGELIST p_Var5;
  HICON pHVar6;
  undefined4 uVar7;
  int iVar8;
  int *local_1c;
  int *local_18;
  int *local_14;
  
  cVar1 = FUN_004673b4(param_1);
  if (cVar1 != '\0') {
    *(undefined1 *)(param_1 + 0x85) = 1;
    FUN_00467c50(param_1);
    iVar2 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x80));
    if (-1 < iVar2 + -1) {
      iVar8 = 0;
      do {
        iVar3 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),iVar8);
        cVar1 = *(char *)(iVar3 + 0xc);
        if (cVar1 == '\0') {
          local_1c = (int *)FUN_004ba078(PTR_PTR_004b84d4,1);
          iVar3 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),iVar8);
          (**(code **)(**(int **)(iVar3 + 0x1c) + 0x14))(*(int **)(iVar3 + 0x1c),0,0);
          iVar3 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),iVar8);
          (**(code **)(*local_1c + 0x54))(local_1c,*(undefined4 *)(iVar3 + 0x1c));
          uVar4 = (**(code **)(*local_1c + 0x2c))();
          iVar3 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),iVar8);
          *(undefined4 *)(iVar3 + 0x14) = uVar4;
          uVar4 = (**(code **)(*local_1c + 0x20))();
          iVar3 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),iVar8);
          *(undefined4 *)(iVar3 + 0x18) = uVar4;
          cVar1 = FUN_0055aee8();
          if (cVar1 == '\0') {
            pHVar6 = (HICON)FUN_004c13f0(local_1c,0);
          }
          else {
            p_Var5 = (HIMAGELIST)FUN_00467588(param_1);
            ImageList_GetBkColor(p_Var5);
            uVar4 = FUN_004358a0();
            pHVar6 = (HICON)FUN_004c153c(local_1c,uVar4);
          }
          uVar4 = FUN_00467588(param_1);
          FUN_0043e2e4(uVar4,pHVar6);
          DestroyIcon(pHVar6);
          FUN_00414340(&local_1c);
        }
        else if (cVar1 == '\x01') {
          local_14 = (int *)FUN_0043cf00(PTR_PTR_00434ed4,1);
          iVar3 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),iVar8);
          (**(code **)(**(int **)(iVar3 + 0x1c) + 0x14))(*(int **)(iVar3 + 0x1c),0,0);
          iVar3 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),iVar8);
          (**(code **)(*local_14 + 0x54))(local_14,*(undefined4 *)(iVar3 + 0x1c));
          uVar4 = (**(code **)(*local_14 + 0x2c))();
          iVar3 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),iVar8);
          *(undefined4 *)(iVar3 + 0x14) = uVar4;
          uVar4 = (**(code **)(*local_14 + 0x20))();
          iVar3 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),iVar8);
          *(undefined4 *)(iVar3 + 0x18) = uVar4;
          uVar4 = FUN_0043d03c(local_14);
          uVar7 = FUN_00467588(param_1);
          FUN_0043e2e4(uVar7,uVar4);
          FUN_00414340(&local_14);
        }
        else if (cVar1 == '\x02') {
          local_18 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
          iVar3 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),iVar8);
          (**(code **)(**(int **)(iVar3 + 0x1c) + 0x14))(*(int **)(iVar3 + 0x1c),0,0);
          iVar3 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),iVar8);
          (**(code **)(*local_18 + 0x54))(local_18,*(undefined4 *)(iVar3 + 0x1c));
          uVar4 = (**(code **)(*local_18 + 0x2c))();
          iVar3 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),iVar8);
          *(undefined4 *)(iVar3 + 0x14) = uVar4;
          uVar4 = (**(code **)(*local_18 + 0x20))();
          iVar3 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),iVar8);
          *(undefined4 *)(iVar3 + 0x18) = uVar4;
          FUN_0043c8ec(local_18,7);
          cVar1 = FUN_0055aee8();
          if (cVar1 == '\0') {
            pHVar6 = (HICON)FUN_004c13f0(local_18,0);
          }
          else {
            p_Var5 = (HIMAGELIST)FUN_00467588(param_1);
            ImageList_GetBkColor(p_Var5);
            uVar4 = FUN_004358a0();
            pHVar6 = (HICON)FUN_004c153c(local_18,uVar4);
          }
          uVar4 = FUN_00467588(param_1);
          FUN_0043e2e4(uVar4,pHVar6);
          DestroyIcon(pHVar6);
          FUN_00414340(&local_18);
        }
        iVar8 = iVar8 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    iVar2 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x80));
    if (0 < iVar2) {
      *(undefined1 *)(param_1 + 0x84) = 1;
      cVar1 = FUN_004d4304(param_1);
      if (cVar1 == '\0') {
        FUN_00429b24(*(undefined4 *)(param_1 + 0x80));
      }
    }
    *(undefined1 *)(param_1 + 0x85) = 0;
  }
  return;
}

