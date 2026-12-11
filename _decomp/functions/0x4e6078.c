// rea decompile_all
// name: FUN_004e6078
// address: 0x4e6078
// body: available
// range: 0x4e6078-0x4e6287 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4e6094 (push 0x4e6288 followed by fs-segment stack chaining); handler 0x4e6288 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e6078(int *param_1,int *param_2)

{
  undefined1 *puVar1;
  uint uVar2;
  BOOL BVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined4 local_48;
  tagPAINTSTRUCT local_44;
  
  puStack_54 = (undefined1 *)(&local_44 + 1);
  local_48 = 0;
  puStack_58 = &LAB_004e6288;
  uStack_5c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_5c;
  uVar2 = GetWindowLongA((HWND)param_1[0x15],-0x10);
  if (((uVar2 & 0x10000) != 0x10000) &&
     (uVar2 = GetWindowLongA((HWND)param_1[0x15],-0x14), (uVar2 & 0x20000) != 0x20000)) {
    iVar4 = *param_2;
    if (iVar4 < 0x15) {
      if (iVar4 == 0x14) {
        BVar3 = IsWindowVisible((HWND)param_1[0x15]);
        if (BVar3 != 0) {
          param_2[3] = 1;
          goto LAB_004e6272;
        }
      }
      else if ((iVar4 == 3) || (iVar4 == 10)) {
        BVar3 = IsWindowVisible((HWND)param_1[0x15]);
        if (BVar3 != 0) {
          *(undefined1 *)(param_1[0x1b] + 0x80) = 1;
          iVar4 = FUN_004e5c34(param_1,param_1[0x15],*param_2,param_2 + 2,param_2[1]);
          param_2[3] = iVar4;
          RedrawWindow((HWND)param_1[0x15],(RECT *)0x0,(HRGN)0x0,0x105);
          goto LAB_004e6272;
        }
      }
      else if (iVar4 == 0xc) {
        BVar3 = IsWindowVisible((HWND)param_1[0x15]);
        if (BVar3 != 0) {
          SendMessageA((HWND)param_1[0x15],0xb,0,0);
          iVar4 = FUN_004e5c34(param_1,param_1[0x15],*param_2,param_2 + 2,param_2[1]);
          param_2[3] = iVar4;
          FUN_004f9234(param_1[0x15],&local_48);
          FUN_00405564(param_1 + 2,local_48);
          *(undefined1 *)(param_1[0x1b] + 0x80) = 1;
          SendMessageA((HWND)param_1[0x15],0xb,1,0);
          RedrawWindow((HWND)param_1[0x15],(RECT *)0x0,(HRGN)0x0,0x105);
          goto LAB_004e6272;
        }
      }
      else if (iVar4 == 0xf) {
        BeginPaint((HWND)param_1[0x15],&local_44);
        BVar3 = IsWindowVisible((HWND)param_1[0x15]);
        if (BVar3 != 0) {
          (**(code **)(*param_1 + 0x1c))(param_1,param_2);
        }
        EndPaint((HWND)param_1[0x15],&local_44);
        goto LAB_004e6272;
      }
    }
    else {
      if (iVar4 == 0x1f) {
        FUN_004e54ec(param_1,param_2);
        goto LAB_004e6272;
      }
      if (iVar4 == 0x85) goto LAB_004e6272;
      if (iVar4 == 0x128) {
        BVar3 = IsWindowVisible((HWND)param_1[0x15]);
        if (BVar3 != 0) {
          FUN_004e54ec(param_1,param_2);
          goto LAB_004e6272;
        }
      }
      else if (iVar4 == 0x317) {
        (**(code **)(*param_1 + 0x1c))(param_1,param_2);
        goto LAB_004e6272;
      }
    }
  }
  FUN_004e54ec(param_1,param_2);
LAB_004e6272:
  puVar1 = puStack_54;
  *in_FS_OFFSET = uStack_5c;
  puStack_54 = &LAB_004e628f;
  puStack_58 = (undefined1 *)0x4e6287;
  FUN_004059e8(&local_48,uStack_5c,puVar1);
  return;
}

