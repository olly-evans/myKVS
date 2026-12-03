# Immediate

- Big/little endian encoding support, convert all to le for now perhaps.
- deserialize() for records for data on disk, containing deserialize() for header within. 

- A record should know its metadata such as file id its located in, valoffset etc..
- A record should have a header which is serialized in one write() followed by the key and value size.

- wrappers around open, put and get for return types and checks.
- finish tests for each error in get().
- init() for KVStore that sets the variables that open does now. Can also init read/write if we need it or not.
- perhaps use a union for filestreams.
- readwrite stores. read-only store. (no active datafile, no active output).
- Move datafile functionality to namespace DF::createPath(), DF::openActive();
- getDatafileToRead() in get().
- getting a missing key  test.
- open takes just the flags, datadir assigned in KVStore::KVStore()
- impl class for KVStore.
- use file permissions in testing_helpers mock files.
- TestHelpers::writeToOffset(stream, path, offset);
- Test for input stream before/after a get().
- Make a testing wrapper function for making mock directory for dir/open/etc.. difficult with ~tempdirguard()
- Store a static counter for temporary directories in a test_.cpp and construct the path somewhere incrementing, labelling the directory manually is inefficient and error-prone.
- Overwritten data must be tombstoned at key lookup.

# Less Immediate
- custom unordered map hash function.
- different binaries into different folders in /bin/. test, bench, etc.
- Test restore against an incomplete record too.
- profile put and get.
- filessytem readahead cache in get to speed up reads.
- stFlags.syncOnPut what is it, how do i implement if i haven't by accident.
- stFlags.readWrite not fully fleshed out and tested. 
- Data-align record class members will perhaps become a bottleneck eventually, could compare current version with a data-aligned version.
- What if user opens an existing store but changes the max filesize? reading from a file isnt always accurate as if a file is too big for the next write we roll-over and write to the next file which means the number of bytes in a full file will rarely be the actual max byte size. Perhaps we store a json or something in our datadir with some metadata, this probably solves multiple problems too. Perhaps just the max file size present?
- KVStore::open() should just be called in kvs constructor.
- Make a testing build in workflows.
- Make two instances and run on the same directory.

- How do I handle a mid-crash write? How does restore deal with a half complete record write? Do we have enough information to restore the data. If yes then restore it and if not then delete the data from disk and keyDir.

- How will restore() handle changes to StoreFlags?