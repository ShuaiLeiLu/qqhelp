// rea decompile_all
// name: FUN_0063cd08
// address: 0x63cd08
// body: available
// range: 0x63cd08-0x63ce3f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x63cd32 (push 0x63ce40 followed by fs-segment stack chaining); handler 0x63ce40 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0063cd8b) */

void FUN_0063cd08(undefined4 param_1,undefined4 param_2)

{
  bool bVar1;
  undefined1 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  int iVar7;
  int *in_FS_OFFSET;
  int local_28;
  undefined1 *local_24;
  undefined4 local_20;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  iVar6 = 4;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  LOCK();
  UNLOCK();
  local_24 = &LAB_0063ce40;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  FUN_0063cee8(param_1);
  iVar6 = FUN_0040559c(param_2);
  bVar1 = true;
  while( true ) {
    iVar3 = FUN_00429bc8(param_1);
    if (-1 < iVar3 + -1) {
      iVar7 = 0;
      do {
        iVar4 = FUN_0063ced4(param_1,iVar7);
        if (DAT_0063ce54 == (*(byte *)(iVar4 + 0x20) & DAT_0063ce50)) {
          if (bVar1) {
            FUN_0063cb3c(iVar4,(int)register0x00000010 + -0x18);
            iVar4 = FUN_0040ca18(param_2,unaff_ESI);
            if (iVar4 == 0) goto LAB_0063ce25;
          }
          else {
            iVar5 = (int)register0x00000010 + -0x1c;
            FUN_0063cb3c(iVar4,&local_20);
            FUN_004057fc(local_20,1,iVar6,iVar5);
            iVar5 = FUN_0040ca18(param_2,unaff_EDI);
            if (iVar5 == 0) {
              FUN_0063cb3c(iVar4,&local_24);
              iVar5 = FUN_0040559c(local_24);
              if ((iVar5 == iVar6) ||
                 (FUN_0063cb3c(iVar4,&local_28), *(char *)(local_28 + iVar6) == ';'))
              goto LAB_0063ce25;
            }
          }
        }
        iVar7 = iVar7 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    if (!bVar1) break;
    bVar1 = false;
  }
LAB_0063ce25:
  puVar2 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_0063ce47;
  local_24 = (undefined1 *)0x63ce3f;
  FUN_00405300(&local_28,5,puVar2);
  return;
}

