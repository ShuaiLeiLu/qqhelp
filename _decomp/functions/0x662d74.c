// rea decompile_all
// name: FUN_00662d74
// address: 0x662d74
// body: available
// range: 0x662d74-0x662fce inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x662da0 (push 0x662fcf followed by fs-segment stack chaining); handler 0x662fcf lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00662d74(int *param_1,byte *param_2)

{
  undefined1 *puVar1;
  char cVar2;
  HWND pHVar3;
  int iVar4;
  bool bVar5;
  byte bVar6;
  undefined4 *puVar7;
  byte *pbVar8;
  undefined4 *in_FS_OFFSET;
  UINT UVar9;
  WPARAM WVar10;
  LPARAM LVar11;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  char *local_3c;
  char *local_38;
  undefined4 local_34;
  char *local_30;
  char *local_2c;
  undefined4 local_28;
  byte local_24 [32];
  
  puStack_4c = local_24 + 0x20;
  local_3c = (char *)0x0;
  local_38 = (char *)0x0;
  local_34 = 0;
  local_30 = (char *)0x0;
  local_2c = (char *)0x0;
  local_28 = 0;
  puStack_50 = &LAB_00662fcf;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  puVar7 = &DAT_00662fe0;
  pbVar8 = local_24;
  for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
    *(undefined4 *)pbVar8 = *puVar7;
    puVar7 = puVar7 + 1;
    pbVar8 = pbVar8 + 4;
  }
  local_24[(int)(uint)(byte)*PTR_DAT_0078765c >> 3] =
       local_24[(int)(uint)(byte)*PTR_DAT_0078765c >> 3] | '\x01' << ((byte)*PTR_DAT_0078765c & 7);
  cVar2 = FUN_0055b480(*param_2,local_24);
  if ((cVar2 == '\0') && ((0x1f < *param_2 || (*param_2 == 0xd)))) {
    bVar5 = false;
  }
  else {
    bVar5 = true;
  }
  bVar6 = 0;
  if (bVar5) {
    if ((*(char *)((int)param_1 + 0x24a) == '\0') && (*param_2 == 0x2d)) {
      bVar6 = 0;
    }
    else {
      bVar6 = 1;
    }
  }
  if ((((*(byte *)(param_1 + 0x8d) ^ 1) & bVar6) != 0) &&
     ((0x1f < *param_2 || (cVar2 = FUN_0055b480(*param_2,&DAT_00663000), cVar2 != '\0')))) {
    bVar6 = 0;
  }
  if (bVar6 != 0) {
    bVar6 = *param_2;
    if (bVar6 < 0x1c) {
      if (((bVar6 != 0x1b) && (bVar6 != 8)) && ((bVar6 == 9 || (bVar6 == 0xd)))) {
        *param_2 = 0;
      }
    }
    else if (bVar6 == 0x2b) {
      FUN_0045a1b0(param_1,&local_34);
      iVar4 = FUN_0040559c(local_34);
      if (0 < iVar4) {
        iVar4 = (**(code **)(*param_1 + 0xcc))();
        if (iVar4 == 0) {
          FUN_0045a1b0(param_1,&local_38);
          if (*local_38 != '+') {
            (**(code **)(*param_1 + 0xdc))(param_1,0);
            FUN_0045a1b0(param_1,&local_3c);
            if (*local_3c == '-') {
              (**(code **)(*param_1 + 0xd8))(param_1,1);
            }
          }
        }
        else {
          LVar11 = 0;
          WVar10 = 0;
          UVar9 = 0xb0;
          pHVar3 = (HWND)FUN_00460b1c(param_1);
          SendMessageA(pHVar3,UVar9,WVar10,LVar11);
        }
      }
    }
    else if ((bVar6 == 0x2d) && (*(char *)((int)param_1 + 0x24a) != '\0')) {
      FUN_0045a1b0(param_1,&local_28);
      iVar4 = FUN_0040559c(local_28);
      if (0 < iVar4) {
        iVar4 = (**(code **)(*param_1 + 0xcc))();
        if (iVar4 == 0) {
          FUN_0045a1b0(param_1,&local_2c);
          if (*local_2c != '-') {
            (**(code **)(*param_1 + 0xdc))(param_1,0);
            FUN_0045a1b0(param_1,&local_30);
            if (*local_30 == '+') {
              (**(code **)(*param_1 + 0xd8))(param_1,1);
            }
          }
        }
        else {
          LVar11 = 0;
          WVar10 = 0;
          UVar9 = 0xb0;
          pHVar3 = (HWND)FUN_00460b1c(param_1);
          SendMessageA(pHVar3,UVar9,WVar10,LVar11);
        }
      }
    }
  }
  puVar1 = puStack_4c;
  *in_FS_OFFSET = uStack_54;
  puStack_4c = &LAB_00662fd6;
  puStack_50 = (undefined1 *)0x662fce;
  FUN_00405300(&local_3c,6,puVar1);
  return;
}

