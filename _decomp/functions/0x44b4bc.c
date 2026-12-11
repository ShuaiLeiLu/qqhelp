// rea decompile_all
// name: FUN_0044b4bc
// address: 0x44b4bc
// body: available
// range: 0x44b4bc-0x44b772 inclusive
// range: 0x44b78c-0x44b794 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x44b4d7 (push 0x44b773 followed by fs-segment stack chaining); handler 0x44b773 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044b4bc(int *param_1,UINT *param_2,HWND param_3,WNDPROC param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int *piVar3;
  HWND hWndTo;
  UINT UVar4;
  undefined4 *in_FS_OFFSET;
  tagPOINT *lpPoints;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  tagPOINT local_10;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_24 = &LAB_0044b773;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  UVar4 = *param_2;
  local_8 = param_1;
  if ((int)UVar4 < 0x105) {
    if (UVar4 != 0x104) {
      if ((int)UVar4 < 0x88) {
        if (UVar4 == 0x87) {
          puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
          cVar2 = FUN_0044b1ac(param_1);
          puVar1 = puStack_20;
          if (cVar2 != '\0') {
            param_2[3] = 4;
            *in_FS_OFFSET = uStack_28;
            return;
          }
        }
        else if (UVar4 == 7) {
          puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
          piVar3 = (int *)FUN_00471a10(param_1);
          puVar1 = puStack_20;
          if ((piVar3 != (int *)0x0) &&
             (cVar2 = (**(code **)(*piVar3 + 0xe8))(piVar3,local_8), puVar1 = puStack_20,
             cVar2 == '\0')) {
            *in_FS_OFFSET = uStack_28;
            return;
          }
        }
        else if (UVar4 == 8) {
          puVar1 = (undefined1 *)((int)register0x00000010 + -4);
          if ((*(byte *)(param_1 + 0x15) & 0x20) != 0) {
            *in_FS_OFFSET = uStack_28;
            return;
          }
        }
        else {
          puVar1 = (undefined1 *)((int)register0x00000010 + -4);
          if ((UVar4 == 0x84) &&
             (puVar1 = (undefined1 *)((int)register0x00000010 + -4),
             (*(byte *)(param_1 + 7) & 0x10) != 0)) {
            param_2[3] = 0xffffffff;
            *in_FS_OFFSET = uStack_28;
            return;
          }
        }
        goto LAB_0044b734;
      }
      if (UVar4 != 0x100) {
        if (UVar4 != 0x101) {
          puVar1 = (undefined1 *)((int)register0x00000010 + -4);
          if (UVar4 == 0x102) {
            puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
            cVar2 = FUN_0045fae8(param_1,param_2);
            if (cVar2 != '\0') {
              *in_FS_OFFSET = uStack_28;
              return;
            }
            if ((((short)param_2[1] == 0xd) || (puVar1 = puStack_20, (short)param_2[1] == 0x1b)) &&
               (cVar2 = FUN_0044b1ac(local_8), puVar1 = puStack_20, cVar2 != '\0')) {
              FUN_0044b1d0(local_8,0);
              *in_FS_OFFSET = uStack_28;
              return;
            }
          }
          goto LAB_0044b734;
        }
        goto LAB_0044b657;
      }
    }
    puVar1 = (undefined1 *)((int)register0x00000010 + -4);
    if ((param_3 != (HWND)param_1[0x91]) &&
       (puStack_20 = (undefined1 *)((int)register0x00000010 + -4),
       cVar2 = FUN_0045f938(param_1,param_2), puVar1 = puStack_20, cVar2 != '\0')) {
      *in_FS_OFFSET = uStack_28;
      return;
    }
  }
  else {
    if (0xbd00 < (int)UVar4) {
      if (((UVar4 != 0xbd02) && (UVar4 != 0xbd04)) &&
         (puVar1 = (undefined1 *)((int)register0x00000010 + -4), UVar4 != 0xbd06))
      goto LAB_0044b734;
LAB_0044b720:
      (**(code **)(*param_1 + 0x74))(param_1,param_2);
      *in_FS_OFFSET = uStack_28;
      return;
    }
    if (UVar4 == 0xbd00) goto LAB_0044b720;
    if (UVar4 != 0x105) {
      if (UVar4 == 0x200) {
        puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0047b4bc(*(undefined4 *)PTR_DAT_007870d0,param_1,param_2);
        puVar1 = puStack_20;
      }
      else {
        puVar1 = (undefined1 *)((int)register0x00000010 + -4);
        if ((UVar4 == 0x205) &&
           (puStack_20 = (undefined1 *)((int)register0x00000010 + -4), cVar2 = FUN_00448d60(param_1)
           , puVar1 = puStack_20, cVar2 != '\0')) {
          local_10.x = (LONG)(short)param_2[2];
          local_10.y = (LONG)*(short *)((int)param_2 + 10);
          UVar4 = 1;
          lpPoints = &local_10;
          hWndTo = (HWND)FUN_00460b1c(local_8);
          MapWindowPoints(param_3,hWndTo,lpPoints,UVar4);
          *(undefined2 *)(param_2 + 2) = (undefined2)local_10.x;
          *(undefined2 *)((int)param_2 + 10) = (undefined2)local_10.y;
          (**(code **)(*local_8 + 0x74))(local_8,param_2);
          *in_FS_OFFSET = uStack_28;
          return;
        }
      }
      goto LAB_0044b734;
    }
LAB_0044b657:
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    cVar2 = FUN_0045fa20(param_1,param_2);
    puVar1 = puStack_20;
    if (cVar2 != '\0') {
      *in_FS_OFFSET = uStack_28;
      return;
    }
  }
LAB_0044b734:
  puStack_20 = puVar1;
  UVar4 = CallWindowProcA(param_4,param_3,*param_2,param_2[1],param_2[2]);
  param_2[3] = UVar4;
  if ((*param_2 == 0x203) && ((*(byte *)(local_8 + 0x14) & 0x80) != 0)) {
    FUN_004045b4(local_8);
  }
  *in_FS_OFFSET = uStack_28;
  return;
}

