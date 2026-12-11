// rea decompile_all
// name: FUN_0055575c
// address: 0x55575c
// body: available
// range: 0x55575c-0x555a63 inclusive
// range: 0x555a7f-0x555aac inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5557ad (push 0x555a64 followed by fs-segment stack chaining); handler 0x555a64 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0055575c(int param_1,UINT *param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  UINT UVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_c8 [128];
  undefined1 *puVar5;
  undefined4 uVar6;
  int local_1c;
  int local_18;
  uint local_14;
  undefined4 local_10;
  int local_c;
  undefined1 auStack_8 [4];
  
  puVar5 = auStack_8 + 4;
  local_c = param_1;
  if (((*(char *)(param_1 + 0x215) != '\x03') || (*(int *)(param_1 + 0x38c) == 0)) ||
     (cVar1 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x38c),0), cVar1 == '\0')) {
    UVar4 = CallWindowProcA(*(WNDPROC *)(local_c + 900),*(HWND *)(local_c + 0x37c),*param_2,
                            param_2[1],param_2[2]);
    param_2[3] = UVar4;
    return;
  }
  uVar6 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_c8 + 0x94;
  UVar4 = *param_2;
  if (UVar4 == 0xa100) {
    if (*(short *)((int)param_2 + 6) == 0x1e) {
      *(undefined4 *)(local_c + 0x390) = 0xfffffffe;
      FUN_00555ca0(local_c);
    }
  }
  else {
    if ((int)UVar4 < 0x85) {
      if (UVar4 == 0x84) {
        if (*(char *)(local_c + 0x22a) != '\0') {
          UVar4 = CallWindowProcA(*(WNDPROC *)(local_c + 900),*(HWND *)(local_c + 0x37c),0x84,
                                  param_2[1],param_2[2]);
          param_2[3] = UVar4;
          cVar1 = FUN_0056e41c(*(undefined4 *)(local_c + 0x38c),0);
          if (((cVar1 != '\0') && (*(char *)(local_c + 0x398) != '\0')) &&
             (iVar2 = FUN_0055568c(param_2[2]), iVar2 != *(int *)(local_c + 0x390))) {
            *(int *)(local_c + 0x390) = iVar2;
            uVar3 = FUN_0056d940(*(undefined4 *)(local_c + 0x38c),local_c,puVar5);
            FUN_005681e0(uVar3,*(undefined4 *)(local_c + 0x37c));
            FUN_00555ca0(local_c);
          }
        }
      }
      else if (UVar4 == 0xf) {
        cVar1 = FUN_0056e41c(*(undefined4 *)(local_c + 0x38c),0);
        if (cVar1 != '\0') {
          FUN_00555ca0(local_c);
          *in_FS_OFFSET = uVar6;
          return;
        }
      }
      else {
        if (UVar4 == 0x14) {
          *in_FS_OFFSET = uVar6;
          return;
        }
        if (UVar4 == 0x82) {
          UVar4 = CallWindowProcA(*(WNDPROC *)(local_c + 900),*(HWND *)(local_c + 0x37c),0x82,
                                  param_2[1],param_2[2]);
          param_2[3] = UVar4;
          *(undefined4 *)(local_c + 0x37c) = 0;
          *(undefined4 *)(local_c + 900) = 0;
          *in_FS_OFFSET = uVar6;
          return;
        }
      }
    }
    else if (UVar4 == 0x202) {
      if (*(char *)(local_c + 0x22a) != '\0') {
        *(undefined4 *)(local_c + 0x388) = 0xffffffff;
        *(undefined1 *)(local_c + 0x3b8) = 0;
      }
    }
    else if (UVar4 == 0x317) {
      FUN_00555ca0(local_c);
    }
    UVar4 = CallWindowProcA(*(WNDPROC *)(local_c + 900),*(HWND *)(local_c + 0x37c),*param_2,
                            param_2[1],param_2[2]);
    param_2[3] = UVar4;
    if (*param_2 == 0x200) {
      if (*(char *)(local_c + 0x3b8) != '\0') {
        FUN_004d6f10(*(undefined4 *)(local_c + 1000),1);
      }
    }
    else if ((*param_2 == 0x201) && (*(char *)(local_c + 0x22a) != '\0')) {
      *(undefined1 *)(local_c + 0x3b8) = 1;
      local_1c = (int)(short)param_2[2];
      local_18 = (int)*(short *)((int)param_2 + 10);
      SendMessageA(*(HWND *)(local_c + 0x37c),0x1206,0,(LPARAM)&local_1c);
      if (((local_14 & 4) == 0) && ((local_14 & 8) == 0)) {
        *(undefined4 *)(local_c + 0x388) = local_10;
      }
      else {
        *(undefined4 *)(local_c + 0x388) = 0xffffffff;
      }
      RedrawWindow(*(HWND *)(local_c + 0x37c),(RECT *)0x0,(HRGN)0x0,1);
    }
  }
  *in_FS_OFFSET = uVar6;
  return;
}

