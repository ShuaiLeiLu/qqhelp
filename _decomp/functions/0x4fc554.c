// rea decompile_all
// name: FUN_004fc554
// address: 0x4fc554
// body: available
// range: 0x4fc554-0x4fc788 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004fc554(undefined4 *param_1,int *param_2,int param_3,char param_4,int param_5)

{
  char cVar1;
  int iVar2;
  BOOL BVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  undefined1 *puVar8;
  undefined1 local_48 [8];
  undefined1 local_40 [36];
  undefined1 local_1c [4];
  int local_18;
  int local_c;
  int *local_8;
  
  local_c = param_3;
  local_8 = param_2;
  iVar2 = FUN_004fccb8(*(undefined4 *)(param_5 + -4),param_1);
  param_1[2] = param_1[4] - iVar2;
  iVar2 = FUN_0056d940(*(undefined4 *)(*(int *)(param_5 + -4) + 0x6c));
  if ((*(char *)(param_1 + 6) == '\0') || (*(int *)(*(int *)(iVar2 + 0x7888) + 0x60) != 1)) {
    iVar4 = FUN_004fadf0(*(undefined4 *)(param_5 + -4),1);
    iVar5 = FUN_004fd524(*(undefined4 *)(param_5 + -4),param_1[1]);
    iVar6 = FUN_00530854(*(undefined4 *)(*(int *)(param_5 + -4) + 0x54),
                         *(undefined4 *)(*(int *)(param_5 + -4) + 0xbc),1);
    uVar7 = (iVar4 - iVar5) + iVar6;
    iVar4 = (int)uVar7 >> 1;
    if (iVar4 < 0) {
      iVar4 = iVar4 + (uint)((uVar7 & 1) != 0);
    }
    FUN_004fe874(*(undefined4 *)(param_5 + -4),local_1c);
    param_1[3] = iVar4 + local_18;
    if (*(int *)(*(int *)(param_5 + -4) + 0xbc) != 0) {
      BVar3 = IsZoomed(*(HWND *)(*(int *)(param_5 + -4) + 0x54));
      if (BVar3 != 0) {
        uVar7 = FUN_00530800(*(undefined4 *)(*(int *)(param_5 + -4) + 0x54),
                             *(undefined4 *)(*(int *)(param_5 + -4) + 0xbc),0);
        iVar4 = (int)uVar7 >> 1;
        if (iVar4 < 0) {
          iVar4 = iVar4 + (uint)((uVar7 & 1) != 0);
        }
        param_1[3] = param_1[3] + iVar4;
      }
    }
    if ((*(int *)(*(int *)(param_5 + -4) + 0xbc) != 0) &&
       (*(int *)(*(int *)(iVar2 + 0x7888) + 0x44) == 1)) {
      param_1[3] = param_1[3] + *(int *)(*(int *)(iVar2 + 0x7888) + 0x40);
    }
    iVar4 = FUN_004fd524(*(undefined4 *)(param_5 + -4),param_1[1]);
    param_1[5] = iVar4 + param_1[3];
  }
  else {
    if (*(int *)(*(int *)(param_5 + -4) + 0xbc) == 0) {
      FUN_004fe874(*(undefined4 *)(param_5 + -4),local_1c);
      param_1[3] = local_18;
    }
    else {
      FUN_004fe874(*(undefined4 *)(param_5 + -4),local_1c);
      param_1[3] = local_18 + *(int *)(*(int *)(iVar2 + 0x7888) + 0x6c);
    }
    if (*(int *)(*(int *)(param_5 + -4) + 0xbc) != 0) {
      BVar3 = IsZoomed(*(HWND *)(*(int *)(param_5 + -4) + 0x54));
      if (BVar3 != 0) {
        param_1[3] = param_1[3] + 3;
      }
    }
    iVar4 = FUN_004fd524(*(undefined4 *)(param_5 + -4),param_1[1]);
    param_1[5] = iVar4 + param_1[3];
  }
  if (-1 < local_c) {
    cVar1 = FUN_004fb088(*(undefined4 *)(param_5 + -4));
    if ((cVar1 == '\0') || (param_4 == '\0')) {
      iVar4 = 1;
    }
    else {
      iVar4 = 0;
    }
    iVar4 = iVar4 + 1;
    iVar2 = *(int *)(iVar2 + 0x788c) + local_c * 0x38;
    FUN_0055af0c(*(undefined4 *)(*(int *)(*(int *)(param_5 + -4) + 0x6c) + 0x4c),0,0,local_40);
    puVar8 = local_40;
    FUN_00407b80(param_1[2],param_1[3],local_48,puVar8,iVar2,iVar4);
    FUN_00525ecc(*(undefined4 *)(*(int *)(*(int *)(param_5 + -4) + 0x6c) + 0x4c),local_48,*param_1,
                 puVar8,iVar2,iVar4);
  }
  *local_8 = *local_8 + 1;
  return;
}

