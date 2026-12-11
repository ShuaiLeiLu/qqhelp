// rea decompile_all
// name: FUN_00578788
// address: 0x578788
// body: available
// range: 0x578788-0x578940 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5787a5 (push 0x578941 followed by fs-segment stack chaining); handler 0x578941 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00578788(int *param_1,int *param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int *piVar6;
  undefined4 *in_FS_OFFSET;
  byte bVar7;
  int aiStackY_17f9 [1518];
  undefined4 uVar8;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_24;
  int local_1d;
  int aiStack_19 [3];
  char local_d;
  int local_c;
  undefined4 local_8;
  
  bVar7 = 0;
  puStack_34 = (undefined1 *)((int)aiStack_19 + 0x15);
  local_24 = 0;
  puStack_38 = &LAB_00578941;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  FUN_005770bc(param_1,param_2);
  if (((param_1[0xa2] != 0) && (param_1[0xa0] != -1)) ||
     (cVar2 = (**(code **)(*(int *)param_1[0x9a] + 0x1c))(), cVar2 == '\0')) {
    (**(code **)(*param_1 + 0x13c))(param_1,&local_c);
    cVar2 = FUN_004045b4(param_1);
    if ((cVar2 == '\0') || (*(char *)((int)param_1 + 0x26d) != '\0')) {
      local_d = *(char *)((int)param_1 + 0x26d);
    }
    else {
      local_d = '\x01';
    }
    iVar3 = param_1[0x9c];
    if (iVar3 < 0) {
      FUN_00436dcc(param_1[0x82],param_1[0x1a]);
      piVar6 = param_2 + (uint)bVar7 * -2 + 1;
      local_1d = *param_2;
      aiStack_19[(uint)bVar7 * -2] = *piVar6;
      aiStack_19[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] = piVar6[(uint)bVar7 * -2 + 1];
      (aiStack_19 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1] =
           (piVar6 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1];
      uVar8 = 0x455;
      FUN_0045a1b0(param_1,&local_24);
      iVar3 = FUN_00574480(param_1[0x82],local_24,&local_1d,uVar8);
      if (local_d == '\0') {
        *param_2 = *param_2 + param_1[0x9c] + local_c + param_1[0x9e];
      }
      else if (local_d == '\x01') {
        param_2[2] = param_2[2] - (param_1[0x9c] + local_c + param_1[0x9e]);
      }
      else if (local_d == '\x02') {
        uVar4 = param_1[0x13] - (local_8 + iVar3 + param_1[0x9e]);
        iVar5 = (int)uVar4 >> 1;
        if (iVar5 < 0) {
          iVar5 = iVar5 + (uint)((uVar4 & 1) != 0);
        }
        param_2[1] = param_2[1] + iVar5 + local_8;
        param_2[3] = iVar3 + param_2[1];
      }
      else if (local_d == '\x03') {
        uVar4 = param_1[0x13] - (local_8 + iVar3 + param_1[0x9e]);
        iVar5 = (int)uVar4 >> 1;
        if (iVar5 < 0) {
          iVar5 = iVar5 + (uint)((uVar4 & 1) != 0);
        }
        param_2[1] = param_2[1] + iVar5;
        param_2[3] = iVar3 + param_2[1];
      }
    }
    else if (local_d == '\0') {
      *param_2 = *param_2 + iVar3 + local_c + param_1[0x9e];
    }
    else if (local_d == '\x01') {
      param_2[2] = param_2[2] - (iVar3 + local_c + param_1[0x9e]);
    }
    else if (local_d == '\x02') {
      param_2[1] = param_2[1] + iVar3 + local_8 + param_1[0x9e];
    }
    else if (local_d == '\x03') {
      param_2[3] = param_2[3] - (iVar3 + local_8 + param_1[0x9e]);
    }
  }
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_00578948;
  puStack_38 = (undefined1 *)0x578940;
  FUN_004052dc(&local_24,uStack_3c,puVar1);
  return;
}

